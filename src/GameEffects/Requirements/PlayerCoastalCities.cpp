#include "GameEffects/Requirements/PlayerCoastalCities.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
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
#include "au/GameEffects/Requirements/PlayerCoastalCities.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b8490
const char * PlayerCoastalCities::GetTypeName() { return "REQUIREMENT_PLAYER_COASTAL_CITIES"; }

// Linux XP2 RVA 0x23b84a0
void PlayerCoastalCities::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b84b0
bool PlayerCoastalCities::OnInitialize(
    const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_iMinimumCities = args.GetNumericValue("MinimumCities", FixedPointT<8>(1)).AsInt();
    m_iPercentage = args.GetNumericValue("Percentage", FixedPointT<8>(0)).AsInt();
    m_bBelowPercentage = args.GetBooleanValue("BelowPercentage", false);

    auto & signals = parameters.GameEffects.GetSignals();
    m_OnCityBuiltHandle = signals.OnCityBuilt.Subscribe(
        // Linux XP2 RVA 0x2411fb0
        [this](GameCore::City::Instance * const & city, bool) {
            OnCityBuilt(city);
        });
    // Linux XP2 RVA 0x2412090
    const auto changed = [this](GameCore::PlayerTypes player,
                                const GameCore::City::Instance * city) {
        OnCityConquered(player, city);
    };
    m_OnCityConqueredHandle = signals.OnCityOccupied.Subscribe(changed);
    m_OnLastCityConqueredHandle = signals.OnLastCityOccupied.Subscribe(changed);
    m_OnCityDestroyedHandle = signals.OnCityDestroyed.Subscribe(
        // Linux XP2 RVA 0x2412170
        [this](GameCore::City::Instance * const & city) {
            OnCityDestroyed(city);
        });
    return true;
}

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
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == city->GetOwner()) ||
        (subject && subject->GetID() == city->GetOwner()))
        Invalidate();
}

// Linux XP2 RVA 0x23b8b80
void PlayerCoastalCities::OnCityDestroyed(const GameEffects::CityReference & city) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == city->GetOwner()) ||
        (subject && subject->GetID() == city->GetOwner()))
        Invalidate();
}

// Linux XP2 RVA 0x23b8ae0
void PlayerCoastalCities::OnCityConquered(GameCore::PlayerTypes, const GameCore::City::Instance * city) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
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
    if (m_bBelowPercentage ? percent < m_iPercentage : percent > m_iPercentage)
        return RequirementState::Met;
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerCoastalCities.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerCoastalCities>> autoregPlayerCoastalCities;
}
