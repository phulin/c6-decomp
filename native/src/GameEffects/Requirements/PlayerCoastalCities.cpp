#include "GameEffects/Requirements/PlayerCoastalCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "RecycledIDContainer.inl"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b8490
const char * PlayerCoastalCities::GetTypeName() { return "REQUIREMENT_PLAYER_COASTAL_CITIES"; }

// Linux XP2 RVA 0x23b84a0
void PlayerCoastalCities::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b87f0
// Linux XP2 RVA 0x23b88c0
PlayerCoastalCities::~PlayerCoastalCities() {
    m_OnCityBuiltHandle.Unsubscribe();
    m_OnCityConqueredHandle.Unsubscribe();
    m_OnLastCityConqueredHandle.Unsubscribe();
    m_OnCityDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b8a40
void PlayerCoastalCities::OnCityBuilt(const GameEffects::CityReference & city) {
    const auto* context = SimpleRequirement::GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = SimpleRequirement::GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == city->GetOwner()) ||
        (subject && subject->GetID() == city->GetOwner()))
        Invalidate();
}

// Linux XP2 RVA 0x23b8b80
void PlayerCoastalCities::OnCityDestroyed(const GameEffects::CityReference & city) {
    const auto* context = SimpleRequirement::GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = SimpleRequirement::GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == city->GetOwner()) ||
        (subject && subject->GetID() == city->GetOwner()))
        Invalidate();
}

// Linux XP2 RVA 0x23b8ae0
void PlayerCoastalCities::OnCityConquered(GameCore::PlayerTypes, const GameCore::City::Instance * city) {
    const auto* context = SimpleRequirement::GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = SimpleRequirement::GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == city->GetOwner()) ||
        (subject && subject->GetID() == city->GetOwner()))
        Invalidate();
}

// Linux XP2 RVA 0x23b88e0
RequirementState PlayerCoastalCities::Test() {
    const auto observer = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    const auto player = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    GameCore::Context::Globals::GetPlayer(observer);
    const auto& subject = GameCore::Context::Globals::GetPlayer(player);
    const int total = static_cast<int>(subject.GetCities().GetCount());
    if (total <= 0 || total < m_iMinimumCities) return RequirementState::NotMet;
    unsigned coastal = 0;
    for (const auto& city : subject.GetCities())
        if (city.GetPlot()->IsCoastalLand(-1)) ++coastal;
    const int percent = static_cast<int>(coastal * 100u) / total;
    return (m_bBelowPercentage ? percent < m_iPercentage : percent > m_iPercentage)
        ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
