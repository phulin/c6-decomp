#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2da66b0
OStream& operator<<(OStream& saveTo, const GameCore::Unit::Operations::OperationQueue& readFrom) {
    saveTo << CurrentVersion;

    const uint uiQueueLength = readFrom.GetSize();
    saveTo << uiQueueLength;
    for (uint i = 0; i < readFrom.GetSize(); ++i) {
        const GameCore::Unit::Operations::Node* pkNode = readFrom.GetAt(i);
        const GameCore::Unit::Operations::BaseHandler* pkHandler =
            GameCore::Unit::Operations::Manager::Get().GetHandler(pkNode->eOperation);
        if (pkHandler) {
            const uint uiHandlerHash = pkHandler->GetHash();
            saveTo << uiHandlerHash;
            pkHandler->Write(saveTo, *pkNode);
        }
    }
    return saveTo;
}

// Linux XP2 RVA 0x2da6780
IStream& operator>>(IStream& loadFrom, GameCore::Unit::Operations::OperationQueue& writeTo) {
    int iVersion;
    loadFrom >> iVersion;

    uint uiQueueLength;
    loadFrom >> uiQueueLength;
    for (uint i = 0; i < uiQueueLength; ++i) {
        uint uiHandlerHash;
        loadFrom >> uiHandlerHash;

        GameCore::Unit::Operations::BaseHandler* pkHandler =
            GameCore::Unit::Operations::Manager::Edit().GetHandlerFromHash(
                static_cast<GameCore::Unit::Operations::Types::TypeHash>(uiHandlerHash));
        if (pkHandler) {
            GameCore::Unit::Operations::Node kOperation;
            kOperation.eOperation =
                GameCore::Unit::Operations::Manager::Get().GetHandlerIDFromHash(
                    static_cast<GameCore::Unit::Operations::Types::TypeHash>(uiHandlerHash));
            if (pkHandler->Read(loadFrom, kOperation)) {
                writeTo.PushBack(kOperation);
            }
        }
    }
    return loadFrom;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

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

// Linux XP2 RVA 0x2da6990
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Operations::Node & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2da69e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Operations::OperationQueue & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Unit::Operations {
OperationQueue::OperationQueue() = default;
}
