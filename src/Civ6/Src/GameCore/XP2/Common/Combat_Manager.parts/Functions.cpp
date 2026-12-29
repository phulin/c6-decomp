#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Reconstruction/inc/GameCore/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "au/GameCore/Combat/Functions.cpp.h"

namespace GameCore::Combat {

// Linux XP2 RVA 0x28c9640
void SendUnitDeathNotification(const Unit::Instance* pkUnit,
        const Unit::Instance* pkKillerUnit, const PlotCoord& kLocation,
        Localization::String& szDeathReportString) {
    Localization::String szSummary;
    {
        szSummary = Localization::Lookup("LOC_NOTIFICATION_UNIT_DIED");
    }
    szDeathReportString << Unit::CManager::GetTypeName(pkUnit);
    Reporting::Notification::Send(pkUnit->GetOwner(),
        0x3f11d594, kLocation,
        szSummary, szDeathReportString);
    Context::Globals::GetGame()->GetSignals().OnUnitKilledInCombat.Dispatch(pkUnit, pkKillerUnit);
}

} // namespace GameCore::Combat
