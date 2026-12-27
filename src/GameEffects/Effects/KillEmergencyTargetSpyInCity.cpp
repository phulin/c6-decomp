#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/Instance.inl"
#include "GameEffects/Effects/KillEmergencyTargetSpyInCity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Emergency/Instance.inl"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "Types/Vector.inl"
#include "au/GameEffects/Effects/KillEmergencyTargetSpyInCity.cpp.h"

// XP2 reads the unit owner and iterates the component IDs without
// additional cleanup edges in Apply.
template const GameCore::PlayerTypes& FAutoVariable<GameCore::PlayerTypes, GameCore::Unit::IInstance>::get() const;
// (conversion instantiation removed)

// Linux XP2 RVA 0x23aec70
bool GameEffects::Effects::KillEmergencyTargetSpyInCity::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aea40
const char * KillEmergencyTargetSpyInCity::GetTypeName() { return "EFFECT_KILL_EMERGENCY_TARGET_SPIES_IN_CITY"; }

// Linux XP2 RVA 0x23aea50
void KillEmergencyTargetSpyInCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23aea60
bool KillEmergencyTargetSpyInCity::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Owner = parameters.Owner;
    return true;
}

// Linux XP2 RVA 0x23aeac0
bool KillEmergencyTargetSpyInCity::Apply(GameEffects::CityReference object) {
    auto & manager = GameCore::Emergency::Manager::Edit();
    GameEffects::ModifierObjectReferenceList modifiers;
    auto * emergencyInterface = m_Owner->QueryInterface<GameEffects::IEmergencyInterface>();
    if (emergencyInterface) {
        const auto & emergencyRef = emergencyInterface->GetEmergency();
        auto * emergency = manager.EditEmergency(emergencyRef);
        if (emergency) {
            const auto & unitContainer = GameCore::Context::Globals::GetMap()->GetUnits();
            const auto & units = unitContainer.GetUnits(object->GetPlot()->GetLocation(), 2);
            for (auto unit = units.begin(); unit != units.end(); ++unit) {
                if (unit->IsValid()) {
                    auto & player = GameCore::Context::Globals::GetPlayer(unit->GetOwner());
                    auto * spy = player.GetUnits().Find(unit->GetID());
                    if (spy && spy->GetOwner() == emergency->GetTarget()) {
                        GameCore::Rules::Espionage::Get().CaptureSpy(spy->GetEspionage().GetOperation(), spy, nullptr);
                    }
                }
            }
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23aec60
bool KillEmergencyTargetSpyInCity::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/KillEmergencyTargetSpyInCity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity>> autoregKillEmergencyTargetSpyInCity;
}
