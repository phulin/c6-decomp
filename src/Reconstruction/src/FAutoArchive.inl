#pragma once

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

// FAutoArchive.cpp defines this method for the library. The body is repeated
// here because the compiler must see that it cannot throw to give
// FAutoVariable::compare the same exception table as XP2.
inline FGameSyncInterface* FAutoArchive::GetGameSyncManager() { return gameSyncManager; }
