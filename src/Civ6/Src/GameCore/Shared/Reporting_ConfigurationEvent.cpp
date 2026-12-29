#include "Reconstruction/inc/GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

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

// Linux XP2 RVA 0x2d48f90
bool IsSuspended() { return false; }

} // namespace GameCore::Reporting::ConfigurationEvent
