#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

namespace GameCore::Interfaces {

// The platform's achievements and statistics. The names are inferred from how
// XP2 calls each entry. XP2 does not call Entry2, Entry4 or Entry8.
class IAchievements1 : public ICvUnknown {
public:
    virtual void Entry2() = 0;
    virtual bool GetStat(const char* name, int& value) = 0;
#ifndef _WIN32
    virtual void Entry4() = 0;
#endif
    virtual bool Unlock(const char* achievement) = 0;
    virtual bool IncrementStat(const char* stat, const char* achievement, int unlockThreshold, int progressDelta, int delta) = 0;
    virtual bool ShowProgress(const char* achievement, uint current, uint required) = 0;
#ifdef _WIN32
    virtual void Entry4() = 0; // position differs on Windows
#endif
    virtual void Entry8() = 0;
    virtual bool SetStat(const char* name, int value) = 0;
};

} // namespace GameCore::Interfaces
