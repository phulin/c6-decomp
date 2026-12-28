#pragma once
#include "GameCore/Reporting/Status/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
namespace GameCore::Reporting::Status {
inline bool IsSuspended() {
    return Context::Globals::IsUnserializing();
}
}
