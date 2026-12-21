#include "GameEffects/Requirements/PlayerMountainCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Cities.hpp"
#include "RecycledIDContainer.inl"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c0e60
const char * PlayerMountainCities::GetTypeName() { return "REQUIREMENT_PLAYER_MOUNTAIN_CITIES"; }

// Linux XP2 RVA 0x23c0e70
void PlayerMountainCities::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c1220
// Linux XP2 RVA 0x23c12f0
PlayerMountainCities::~PlayerMountainCities() {
    m_OnCityBuiltHandle.Unsubscribe();
    m_OnCityConqueredHandle.Unsubscribe();
    m_OnLastCityConqueredHandle.Unsubscribe();
    m_OnCityDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c1520
void PlayerMountainCities::OnCityBuilt(const GameEffects::CityReference & city) {
    const auto* context = SimpleRequirement::GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = SimpleRequirement::GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == city->GetOwner()) ||
        (subject && subject->GetID() == city->GetOwner()))
        Invalidate();
}

// Linux XP2 RVA 0x23c1660
void PlayerMountainCities::OnCityDestroyed(const GameEffects::CityReference & city) {
    const auto* context = SimpleRequirement::GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = SimpleRequirement::GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == city->GetOwner()) ||
        (subject && subject->GetID() == city->GetOwner()))
        Invalidate();
}

// Linux XP2 RVA 0x23c15c0
void PlayerMountainCities::OnCityConquered(GameCore::PlayerTypes, const GameCore::City::Instance * city) {
    const auto* context = SimpleRequirement::GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = SimpleRequirement::GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == city->GetOwner()) ||
        (subject && subject->GetID() == city->GetOwner()))
        Invalidate();
}

// Linux XP2 RVA 0x23c1310
RequirementState PlayerMountainCities::Test() {
    const auto owner = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    const auto subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    GameCore::Context::Globals::GetPlayer(owner);
    const auto& player = GameCore::Context::Globals::GetPlayer(subject);
    const int total = static_cast<int>(player.GetCities().GetCount());
    if (total <= 0 || total < m_iMinimumCities) return RequirementState::NotMet;
    int count = 0;
    for (const auto& city : player.GetCities()) {
        if (IsMountainWithinXTiles(city.GetPlot(), m_iDistanceToMountain)) ++count;
    }
    const int percent = count * 100 / total;
    const bool met = m_bBelowPercentage ? percent < m_iPercentage : percent > m_iPercentage;
    return met ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
