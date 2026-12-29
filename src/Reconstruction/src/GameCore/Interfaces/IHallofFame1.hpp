#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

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
