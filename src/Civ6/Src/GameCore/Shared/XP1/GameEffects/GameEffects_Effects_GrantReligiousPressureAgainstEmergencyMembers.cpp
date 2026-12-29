#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_GrantReligiousPressureAgainstEmergencyMembers.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>> autoregGrantReligiousPressureVersusEmergencyMembers;
}
