#include "GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Type.hpp"
#include "au/GameCore/Reporting/ConfigurationEvent/Functions.cpp.h"

namespace GameCore::Reporting::ConfigurationEvent {

static bool ms_bEnabled = true;

// Linux XP2 RVA 0x2d48f70
bool Enable(bool state) {
    return std::exchange(ms_bEnabled, state);
}

// Linux XP2 RVA 0x2d48f80
bool IsEnabled() {
    return ms_bEnabled;
}

// Linux XP2 RVA 0x2d48f90
bool IsSuspended() { return false; }

// Linux XP2 RVA 0x2d49030
int Send(Type kEvent, ConfigurationValues& kConfig) {
    if (IsEnabled()) {
        Data::TypedVariantVectorMap kParameters;
        kParameters.SetVariant(0xa1e5a149u, kEvent.m_hSubType);
        return Context::Globals::GetEngineUtility()->SendConfigurationEvent(kEvent.m_hType, kParameters, &kConfig);
    }
    return -1;
}

// Linux XP2 RVA 0x2d490c0
int Send(Type kEvent, PlayerTypes ePlayer, ConfigurationValues& kConfig) {
    if (IsEnabled()) {
        Data::TypedVariantVectorMap kParameters;
        kParameters.SetVariant(0xa1e5a149u, kEvent.m_hSubType);
        kParameters.SetVariant(0xf06a2af2u, static_cast<int>(ePlayer));
        return Context::Globals::GetEngineUtility()->SendConfigurationEvent(kEvent.m_hType, kParameters, &kConfig);
    }
    return -1;
}

} // namespace GameCore::Reporting::ConfigurationEvent
