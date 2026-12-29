#pragma once
#include "Reconstruction/inc/GameCore/Reporting/Status/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
namespace GameCore::Reporting::Status {
inline bool IsSuspended() {
    return Context::Globals::IsUnserializing();
}
}
