#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include <cstddef>

class FAutoArchive;
struct NetGameSyncCheck;
struct NetGameSyncSnapshot;
namespace Serialization { class MemoryOStream; }

// Method order from Civ6's FGameSyncManager vtable at 0x53b4e20.
class FGameSyncInterface {
public:
    virtual bool RegisterAutoArchiveInstance(FAutoArchive*) = 0;
    virtual bool UnregisterAutoArchiveInstance(FAutoArchive*) = 0;
    virtual std::size_t GetNumRegisteredAutoArchives() const = 0;
    virtual void StartGameSyncCheck() = 0;
    virtual void HandleNetGameSyncCheck(NetGameSyncCheck&) = 0;
    virtual void HandleNetGameSyncSnapshot(NetGameSyncSnapshot&) = 0;
    virtual bool CheckGameSyncComplete() = 0;
    virtual Serialization::MemoryOStream& GetAutoVariableCompareStream() = 0;
    virtual Serialization::MemoryOStream& GetAutoVariableDataStream() = 0;
};
