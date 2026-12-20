#include "GameCore/Unit/Operations/BuildImprovement.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d98720
GameCore::Unit::Operations::Types::TypeHash BuildImprovement::GetOperationHash() {
    return Types::TypeHash::BUILD_IMPROVEMENT;
}

} // namespace GameCore::Unit::Operations
