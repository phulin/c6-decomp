#include "Reconstruction/inc/GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.h"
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
