#include "GameCore/Game/Signals.inl"
#include "GameCore/Combat/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Combat/Functions.cpp.h"

namespace GameCore::Combat {

// Linux XP2 RVA 0x28c9640
void SendUnitDeathNotification(const Unit::Instance* pkUnit,
        const Unit::Instance* pkKillerUnit, const PlotCoord& kLocation,
        Localization::String& szDeathReportString) {
    Localization::String szSummary;
    {
        const Localization::String szText = Localization::Lookup("LOC_NOTIFICATION_UNIT_DIED");
        szSummary = szText;
    }
    szDeathReportString << Unit::CManager::GetTypeName(pkUnit);
    Reporting::Notification::Send(pkUnit->GetOwner(),
        Reporting::Notification::Type(0x3f11d594), kLocation,
        szSummary, szDeathReportString);
    Context::Globals::GetGame()->GetSignals().OnUnitKilledInCombat.Dispatch(pkUnit, pkKillerUnit);
}

} // namespace GameCore::Combat
