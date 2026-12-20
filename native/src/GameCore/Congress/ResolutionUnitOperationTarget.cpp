#include "GameCore/Congress/ResolutionUnitOperationTarget.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5ec00
const char * ResolutionUnitOperationTarget::GetResolutionTypeString() const { return "OperationType"; }

} // namespace GameCore::Congress
