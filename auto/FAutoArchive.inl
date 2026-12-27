#pragma once
#include "FAutoArchive.hpp"
inline std::uint64_t FAutoArchive::GetID() const { return header.GetID(); }
inline FGameSyncInterface* FAutoArchive::GetGameSyncManager() { return gameSyncManager; }
