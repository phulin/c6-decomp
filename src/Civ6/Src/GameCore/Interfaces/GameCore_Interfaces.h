#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantVectorMap; }

namespace GameCore::Interfaces {

using VariantParameters = ::Data::TypedVariantVectorMap;

} // namespace GameCore::Interfaces

namespace Data { class TypedVariant; }

namespace GameCore::Interfaces {

using VariantParameter = ::Data::TypedVariant;

} // namespace GameCore::Interfaces

#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Interfaces {

class ICvUnknown {
public:
    // XP2 declaration 0x293b2f0
    static ::Types::GUID GetInterfaceId();
    // XP2 declaration 0x290bba0
    static void operator delete(void * p);
    virtual void * QueryInterface(::Types::GUID) = 0;
protected:
    virtual void Destroy() = 0;
};

// Linux XP2 RVA 0x290bba0
inline void ICvUnknown::operator delete(void * p) {
    if (p) static_cast<ICvUnknown*>(p)->Destroy();
}

} // namespace GameCore::Interfaces

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Interfaces {

enum class ContextUpdateResult : uint { NONE = 0, NEED_LOGIC_UPDATE = 618157636, };

inline ::Types::GUID ICvUnknown::GetInterfaceId() {
    static const ::Types::GUID id = {0xd70014ae, 0xd960, 0x4668,
            {0xbd, 0x97, 0x88, 0xa9, 0xc5, 0xb3, 0x6b, 0x9a}};
    return id;
}
}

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

#include <ctime>

namespace GameCore::Interfaces {

// Civ6 implements this as Application::GameSummary, which supplies the method
// names and arguments. Its constructor is at 0x2f59530.
class IHallofFame1 : public ICvUnknown {
public:
    virtual bool BeginGameTransfer(const char* szRuleset) = 0;
    virtual void FinishedGameTransfer() = 0;
    virtual int CreateGame(const char* szRuleset, int eGameMode, int iTurnCount,
        const char* szGameSpeedType, const char* szMapSizeType, const char* szMap,
        const char* szStartEraType, int iStartTurn, int eVictorTeam,
        const char* szVictoryType, std::time_t uiLastPlayed) = 0;
    virtual void SetRulesetType(const char* szRuleset, const char* szType,
        const char* szKind, const char* szName, const char* szIcon) = 0;
    virtual int CreateObject(int iGame, int iPlayerObject, const char* szType,
        const char* szName, int iPlotIndex, const char* szExtraData, const char* szIcon) = 0;
    virtual void CreatePlayer(int iObject, bool bIsLocal, bool bIsAI, bool bIsMajor,
        const char* szLeaderType, const char* szLeaderName,
        const char* szCivilizationType, const char* szCivilizationName,
        const char* szDifficultyType, int iScore, int iPlayer, int iTeam) = 0;
    virtual void SetGameDataPoint(const char* szDataPoint, int iGame, const char* szValueType,
        int iValueObject, const char* szValue, int iValue, bool bHasNumericValue) = 0;
    virtual void SetObjectDataPoint(const char* szDataPoint, int iObject, const char* szValueType,
        int iValueObject, const char* szValue, int iValue, bool bHasNumericValue) = 0;
    virtual int CreateGameDataset(const char* szDataSet, int iGame, const char* szType) = 0;
    virtual int CreateObjectDataset(const char* szDataSet, int iObject, const char* szType) = 0;
    virtual void SetDatasetValue(int iDataset, int x, int y) = 0;
};

} // namespace GameCore::Interfaces
