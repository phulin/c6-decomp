#include "GameCore/Player/ReligionAccess.inl"
#include "FixedPointT.inl"
#include "RecycledIDContainer.inl"
#include "GameEffects/Effects/GrantReligiousPressureVersusEmergencyMembers.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Emergency/Instance.inl"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "Types/Vector.inl"
#include "au/GameEffects/Effects/GrantReligiousPressureVersusEmergencyMembers.cpp.h"

// Linux XP2 RVA 0x23aea30
bool GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ae5d0
const char * GrantReligiousPressureVersusEmergencyMembers::GetTypeName() { return "EFFECT_GRANT_RELIGIOUS_PRESSURE_BURST"; }

// Linux XP2 RVA 0x23ae5e0
void GrantReligiousPressureVersusEmergencyMembers::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ae5f0
bool GrantReligiousPressureVersusEmergencyMembers::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Owner = parameters.Owner;
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Range = args.GetNumericValue("Range", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23ae710
bool GrantReligiousPressureVersusEmergencyMembers::Apply(GameEffects::CityReference object) {
    auto & emergencyManager = GameCore::Emergency::Manager::Edit();
    GameEffects::ModifierObjectReferenceList modifierObjects;
    auto * emergencyInterface = m_Owner->QueryInterface<GameEffects::IEmergencyInterface>();
    auto & player = GameCore::Context::Globals::GetPlayer(object->GetOwner());
    static_cast<void>(player);

    if (!emergencyInterface) return true;

    const auto & emergencyRef = emergencyInterface->GetEmergency();
    auto * emergency = emergencyManager.EditEmergency(emergencyRef);
    if (!emergency) return true;

    const auto religion = GameCore::Context::Globals::GetPlayer(emergency->GetTarget())
        .GetReligion().GetReligionTypeCreated();
    if (religion == GameCore::ReligionTypes::NO_RELIGION) return false;

    ::Types::Vector<GameCore::ReligionTypes, ::Types::LinearAlloc::Default<1, 0> > memberReligions;
    for (auto member = emergency->GetMemberPlayers(); member != emergency->GetMemberPlayersEnd(); ++member) {
        memberReligions.push_back(GameCore::Context::Globals::GetPlayer(*member)
            .GetReligion().GetReligionTypeCreated());
    }

    for (auto * pkLoopPlayer : GameCore::Player::Manager::GetInstance().EditWasEverAlive()) {
        auto & kPlayerCities = pkLoopPlayer->EditCities();
        for (auto city = kPlayerCities.Begin(); city != kPlayerCities.End(); ++city) {
            if (GameCore::Context::Globals::GetMap()->GetPlotDistance(
                    city->GetLocation(), object->GetLocation()) <= m_Range) {
                city->EditReligion().AddReligiousPressure(
                    GameCore::City::FOLLOWER_CHANGE_EMERGENCY, religion,
                    FixedPointT<8>(m_Amount), static_cast<GameCore::PlayerTypes>(-1));
                for (const auto eMemberReligion : memberReligions) {
                    if (eMemberReligion != GameCore::ReligionTypes::NO_RELIGION) {
                        city->EditReligion().RemovePressureOneReligion(
                            eMemberReligion, FixedPointT<8>(m_Amount), emergency->GetTarget());
                    }
                }
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x23aea20
bool GrantReligiousPressureVersusEmergencyMembers::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantReligiousPressureVersusEmergencyMembers.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>> autoregGrantReligiousPressureVersusEmergencyMembers;
}
