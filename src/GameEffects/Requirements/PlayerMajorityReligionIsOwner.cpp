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
#include "GameCore/Game/ReligionData.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "au/GameEffects/Requirements/PlayerMajorityReligionIsOwner.cpp.h"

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

// Linux XP2 RVA 0x2387620
void PlayerMajorityReligionIsOwner::OnCityChangedReligion(
    const GameCore::City::Instance* city,
    const GameCore::ReligionTypes&,
    const GameCore::ReligionTypes&) {
    if (!city) return;
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (subject && city->GetOwner() == subject->GetPlayerId()) Invalidate();
}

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

// Linux XP2 RVA 0x2387530
RequirementState PlayerMajorityReligionIsOwner::Test() {
    const auto* context = GetContext()->QueryInterface<ITeamInterface>();
    if (!context) return RequirementState::NotMet;
    const auto* team = context->GetTeamPlayers();
    if (!team) return RequirementState::NotMet;
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!subject) return RequirementState::NotMet;
    const auto* player = subject->GetPlayer();
    if (!player) return RequirementState::NotMet;
    const auto type = player->GetReligion().GetReligionInMajorityOfCities();
    if (type == GameCore::ReligionTypes::NO_RELIGION) return RequirementState::NotMet;
    const auto* religion = GameCore::Game::Religion::Get().GetReligion(type);
    if (!religion || religion->m_eFounder == GameCore::PlayerTypes::NO_PLAYER)
        return RequirementState::NotMet;
    for (const auto* member : *team) {
        if (religion->m_eFounder == member->GetID()) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerMajorityReligionIsOwner.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerMajorityReligionIsOwner>> autoregPlayerMajorityReligionIsOwner;
}
