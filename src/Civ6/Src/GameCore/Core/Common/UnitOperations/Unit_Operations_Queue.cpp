#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "au/Serialization/GameCore/Unit/Operations/OperationQueue.cpp.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/Unit/Operations/NodeText.cpp.h"
#include "au/GameCore/Unit/Operations/OperationQueue.cpp.h"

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

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "au/GameCore/Unit/Operations/Operation.cpp.h"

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
