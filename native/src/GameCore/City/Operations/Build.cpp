#include "GameCore/City/Operations/Build.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/City/Operations/Request.hpp"
#include "GameCore/City/Operations/XP2/Build.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::City::Operations {

// Linux XP2 RVA 0x28219d0
GameCore::City::Operations::Build * Build::Create() { return new Build(); }

} // namespace GameCore::City::Operations
