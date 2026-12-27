#pragma once
#include "GameCore/Reporting/Notification/Functions.hpp"
namespace GameCore::Reporting::Notification {
inline Notifications::Severity::Types GetSeverityTypeFromHash(uint hash) {
    using Severity = Notifications::Severity::Types;
    switch (hash) {
    case 0xfbd0c5d4: return Severity::LOW;
    case 0x28f649bb: return Severity::MEDIUM;
    case 0x386ff61e: return Severity::HIGH;
    case 0xba9f3062: return Severity::VERY_HIGH;
    case 0x6e897878: return Severity::CRITICAL;
    default: return hash < 5 ? Severity(hash) : Severity::NO_SEVERITY;
    }
}
}
