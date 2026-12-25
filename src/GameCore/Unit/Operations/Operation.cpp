#include "GameCore/Unit/Operations/Operation.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/SharedParameters/Instance.hpp"
#include "GameCore/Unit/Operations/BaseHandler.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x213d4a0
Operation::Operation(GameCore::UnitOperationTypes eOperation)
    : eOperation(eOperation),
      eDirective(GameCore::UnitOperationDirective::NO_DIRECTIVE),
      pkParameters(),
      iFlags(0) {}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x213d6c0
Operation::Operation()
    : eOperation(GameCore::UnitOperationTypes::NO_OPERATION),
      eDirective(GameCore::UnitOperationDirective::NO_DIRECTIVE),
      pkParameters(),
      iFlags(0) {}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da6890
AutoVariableString Operation::toString() const {
    const char* name = "UNKNOWN";
    if (const BaseHandler* handler = Manager::Get().GetHandler(eOperation)) {
        if (const Definition::UnitOperation* definition =
                Definitions::GetUnitOperationDefinitions().Find(handler->GetHash()))
            name = definition->GetTypeName();
    }
    AutoVariableString result;
    result.reserve(128);
    result.sprintf("eOperation: %s (%i), eDirective: %i, iFlags: %i, ", name, eOperation, eDirective, iFlags);
    if (pkParameters) result += pkParameters->toString();
    return result;
}

} // namespace GameCore::Unit::Operations
