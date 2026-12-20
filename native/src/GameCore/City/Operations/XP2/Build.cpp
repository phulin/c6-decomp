#include "GameCore/City/Operations/XP2/Build.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/City/Operations/Request.hpp"
#include "GameCore/Messages/CityOperation.hpp"

namespace GameCore::City::Operations::XP2 {

// Linux XP2 RVA 0x2824330
GameCore::City::Operations::XP2::Build * Build::Create() { return new Build(); }

} // namespace GameCore::City::Operations::XP2
