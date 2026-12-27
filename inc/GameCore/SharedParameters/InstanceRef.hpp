#pragma once

#include "Libraries.hpp"

namespace GameCore::SharedParameters { struct Instance; }

namespace GameCore::SharedParameters {

using InstanceRef = std::shared_ptr<GameCore::SharedParameters::Instance>;

} // namespace GameCore::SharedParameters
