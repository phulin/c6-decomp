#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_KillEmergencyTargetSpyInCity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameEffects/Effects/KillEmergencyTargetSpyInCity.cpp.h"

#include "Reconstruction/src/GameCore/Unit/ArchivedOwner.inl"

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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity>> autoregKillEmergencyTargetSpyInCity;
}
