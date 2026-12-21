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
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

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

// Linux XP2 RVA 0x23bf750
bool PlayerIsSameReligion::OnInitialize(const RequirementParameters& parameters) {
    m_OnCityConvertedHandle = parameters.GameEffects.GetSignals().OnCityConverted.Subscribe(
        // Linux XP2 RVA 0x2415040
        [this](
            const GameCore::Player::Instance* pkConvertingPlayer,
            const GameCore::Player::Instance* pkConvertedPlayer,
            const GameCore::City::Instance&) {
            OnCityConverted(pkConvertingPlayer, pkConvertedPlayer);
        });
    return true;
}

// Linux XP2 RVA 0x23bf880
RequirementState PlayerIsSameReligion::Test() {
    auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    auto* target = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!owner || !target) return RequirementState::NotMet;
    const auto* context = owner->GetPlayer();
    const auto* subject = target->GetPlayer();
    const auto id = context->GetID();
    return ArePlayersFollowingSameReligion(id, subject->GetID())
        ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
