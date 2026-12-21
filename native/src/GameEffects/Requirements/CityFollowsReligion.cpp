#include "GameEffects/Requirements/CityFollowsReligion.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IReligionInterface.hpp"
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
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2374d70
const char * CityFollowsReligion::GetTypeName() { return "REQUIREMENT_CITY_FOLLOWS_RELIGION"; }

// Linux XP2 RVA 0x2374d80
void CityFollowsReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2374e40
// Linux XP2 RVA 0x2374ea0
CityFollowsReligion::~CityFollowsReligion() {
    m_OnCityChangesReligionEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2374fd0
void CityFollowsReligion::OnCityChangedReligion(
    const GameEffects::CityReference & city,
    const GameCore::ReligionTypes &,
    const GameCore::ReligionTypes &) {
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetID() == city->GetID()) Invalidate();
}

// Linux XP2 RVA 0x2374d90
bool CityFollowsReligion::OnInitialize(const RequirementParameters& parameters) {
    m_OnCityChangesReligionEventHandle = parameters.GameEffects.GetSignals().OnCityChangesReligion.Subscribe(
        // Linux XP2 RVA 0x23fd920
        [this](GameCore::City::Instance* const& city, GameCore::ReligionTypes const& eBefore, GameCore::ReligionTypes const& eAfter) {
            OnCityChangedReligion(city, eBefore, eAfter);
        });
    return true;
}

// Linux XP2 RVA 0x2374ec0
RequirementState CityFollowsReligion::Test() {
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<ICityInterface>();
    const auto* city = view ? view->GetCity() : nullptr;
    if (!city) return RequirementState::NotMet;
    const auto& owner = GameCore::Context::Globals::GetPlayer(city->GetOwner());
    const auto& context = SimpleRequirement::GetContext();
    if (const auto* religion = context->TryQueryInterface<IReligionInterface>()) {
        const auto type = std::get<1>(religion->GetReligion());
        RequirementState result = RequirementState::Met;
        if (city->GetReligion().GetMajorityReligion() != type) {
            if (!owner.GetReligion().GainsAllFollowerBeliefs()) result = RequirementState::NotMet;
            else if (city->GetReligion().GetNumFollowers(type) <= 0) result = RequirementState::NotMet;
        }
        return result;
    }
    const auto* player = context->QueryInterface<IPlayerInterface>();
    if (!player) return RequirementState::NotMet;
    const auto* created = player->GetPlayer()->GetReligion().GetReligionCreated();
    return created && city->GetReligion().GetMajorityReligion() == created->m_eReligion
        ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
