#include "GameCore/Unit/Operations/BaseHandler.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/OperationQueue.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "au/Serialization/GameCore/Unit/Operations/OperationQueue.cpp.h"

namespace Serialization {

static const int CurrentVersion_Unit_Operations_OperationQueue = 1;

// Linux XP2 RVA 0x2da66b0
OStream& operator<<(OStream& saveTo, const GameCore::Unit::Operations::OperationQueue& readFrom) {
    saveTo << CurrentVersion_Unit_Operations_OperationQueue;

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
