#include "FAutoArchive.hpp"

// Linux XP2 RVA 0x1fe9980
std::uint64_t FAutoArchive::GetID() const { return header.GetID(); }

// Linux XP2 RVA 0x1fe5c40
FAutoArchiveHeader& FAutoArchive::getHeader() { return header; }

// Linux XP2 RVA 0x1fe9950
FGameSyncInterface* FAutoArchive::GetGameSyncManager() { return gameSyncManager; }

// Inlined into the XP2 edit and assignment paths, including 0x265b610.
void FAutoArchive::touch(FAutoVariableBase& variable) {
    dirty.insert(&variable);
}
