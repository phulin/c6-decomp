#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/GameSpeed.hpp"
#include "GameCore/Definition/GameSpeed_Turn.hpp"
#include "GameCore/Definition/GameSpeedReference.hpp"
#include "GameCore/Definition/GameSpeed_TurnReference.hpp"
#include "GameCore/Definition/StartEra.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Calendar.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"

#include <algorithm>

namespace GameCore::Game {

// Linux XP2 RVA 0x29642b0
int Calendar::GetStartYear(GameCore::CalendarTypes eCalendar, GameCore::EraTypes eStartEra) {
    if (eCalendar == GameCore::CalendarTypes::CALENDAR_DEFAULT ||
        eCalendar == GameCore::CalendarTypes::CALENDAR_STANDARD) return -4000;

    const uint eStartEraHash = GameCore::Types::GetHash(eStartEra);
    const GameCore::Definition::StartEraCollection & kEras = GameCore::Definitions::GetStartEraDefinitions();
    const GameCore::Definition::StartEraCollection & kEraDefinitions = GameCore::Definitions::GetStartEraDefinitions();
    for (const GameCore::Definition::StartEra * kEra : kEraDefinitions) {
        if (GameCore::Utilities::MakeHash(kEra->GetEraType()) == eStartEraHash) return kEra->GetYear();
    }
    return -4000;
}

// Linux XP2 RVA 0x2964670
int Calendar::GetTurnYearForGame(int iGameTurn, GameCore::CalendarTypes eCalendar,
                                 GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra) {
    const int iNumMonths = GameCore::Definitions::GetMonthDefinitions().GetCount();
    const int iMonthCount = iNumMonths > 0 ? iNumMonths : 1;
    return GetTurnMonthForGame(iGameTurn, eCalendar, eSpeed, eStartEra) / iMonthCount;
}

// Linux XP2 RVA 0x2964bf0
int Calendar::GetTurnMonthForGame(int iGameTurn, GameCore::CalendarTypes eCalendar,
                                  GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra) {
    const int iNumMonths = GameCore::Definitions::GetMonthDefinitions().GetCount();
    const int iNumSeasons = GameCore::Definitions::GetSeasonDefinitions().GetCount();
    const int iMonthCount = iNumMonths > 0 ? iNumMonths : 1;
    iGameTurn -= (iGameTurn > 0);
    int iTurnMonth = 0;
    int iTurnCount = 0;
    int iI = 0;
    const GameCore::GameSpeedTypes iGameSpeedIndex = GameCore::Types::GetIndex(eSpeed);
    const int iStartYear = GetStartYear(eCalendar, eStartEra);
    iTurnMonth = iStartYear * iMonthCount;

    switch (eCalendar) {
    case GameCore::CalendarTypes::CALENDAR_DEFAULT:
    case GameCore::CalendarTypes::CALENDAR_STANDARD:
    case GameCore::CalendarTypes::CALENDAR_STANDARD_FROM_START_ERA: {
        const GameCore::Definition::GameSpeedCollection & kSpeeds = GameCore::Definitions::GetGameSpeedDefinitions();
        const GameCore::Definition::GameSpeedReference gameSpeedRef = kSpeeds.At(static_cast<uint>(
            iGameSpeedIndex == GameCore::GameSpeedTypes::NO_GAMESPEED
                ? static_cast<GameCore::GameSpeedTypes>(0) : iGameSpeedIndex));
        const GameCore::Definition::GameSpeed_TurnReferenceCollection & kGameSpeedTurns = gameSpeedRef->GetGameSpeedTurnCollection();
        const int iGameSpeedNumTurnIncrements = kGameSpeedTurns.GetCount();
        for (iI = 0; iI < iGameSpeedNumTurnIncrements; ++iI) {
            const GameCore::Definition::GameSpeed_TurnReference gameSpeedTurnRef = kGameSpeedTurns.At(static_cast<uint>(iI));
            const int iSegmentTurnCount = iTurnCount + gameSpeedTurnRef->GetTurnsPerIncrement();
            const int iMonthIncrement = gameSpeedTurnRef->GetMonthIncrement();
            if (iGameTurn <= iSegmentTurnCount) {
                iTurnMonth += (iGameTurn - iTurnCount) * iMonthIncrement;
                iTurnCount = iGameTurn;
                break;
            }
            iTurnMonth += gameSpeedTurnRef->GetTurnsPerIncrement() * iMonthIncrement;
            iTurnCount += gameSpeedTurnRef->GetTurnsPerIncrement();
        }
        iGameTurn -= iTurnCount;
        if (iGameTurn > 0) {
            const GameCore::Definition::GameSpeed_TurnReference gameSpeedTurnRef =
                kGameSpeedTurns.At(static_cast<uint>(iGameSpeedNumTurnIncrements - 1));
            iTurnMonth += iGameTurn * gameSpeedTurnRef->GetMonthIncrement();
        }
        break;
    }
    case GameCore::CalendarTypes::CALENDAR_YEARS:
        iTurnMonth += iMonthCount * iGameTurn;
        break;
    case GameCore::CalendarTypes::CALENDAR_BI_YEARLY:
        iTurnMonth += iMonthCount * iGameTurn * 2;
        break;
    case GameCore::CalendarTypes::CALENDAR_SEASONS: {
        const int iSeasonCount = iNumSeasons > 0 ? iNumSeasons : 1;
        iTurnMonth += (iMonthCount * iGameTurn) / iSeasonCount;
        break;
    }
    case GameCore::CalendarTypes::CALENDAR_MONTHS:
        iTurnMonth += iGameTurn;
        break;
    default:
        break;
    }
    return iTurnMonth;
}

// Linux XP2 RVA 0x2964df0
int Calendar::GetTurnFromDate(GameCore::CalendarTypes eCalendar, int iYear, int iMonth,
                              GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra) {
    const int iNumMonths = GameCore::Definitions::GetMonthDefinitions().GetCount();
    const int iNumSeasons = GameCore::Definitions::GetSeasonDefinitions().GetCount();
    const int iMonthCount = std::max(1, iNumMonths);
    const int iSeasonCount = std::max(1, iNumSeasons);
    int iTurnMonth = iMonth;
    int iTurnCount = 0;
    const int iGameSpeedIndex = static_cast<int>(GameCore::Types::GetIndex(eSpeed));
    int iCalendarStartYear = GetStartYear(eCalendar, eStartEra);
    iTurnMonth %= iMonthCount;
    iYear = std::max(iCalendarStartYear, iYear);
    iYear -= iCalendarStartYear;
    const int iTurnMonthDelta = iYear * iMonthCount;

    switch (eCalendar) {
    case GameCore::CalendarTypes::CALENDAR_DEFAULT:
    case GameCore::CalendarTypes::CALENDAR_STANDARD:
    case GameCore::CalendarTypes::CALENDAR_STANDARD_FROM_START_ERA: {
        const GameCore::Definition::GameSpeedCollection & kSpeeds = GameCore::Definitions::GetGameSpeedDefinitions();
        const GameCore::Definition::GameSpeedReference gameSpeedRef = kSpeeds.At(static_cast<uint>(
            iGameSpeedIndex == -1 ? 0 : iGameSpeedIndex));
        if (gameSpeedRef) {
            const GameCore::Definition::GameSpeed_TurnReferenceCollection & kGameSpeedTurns = gameSpeedRef->GetGameSpeedTurnCollection();
            const int iGameSpeedNumTurnSegments = kGameSpeedTurns.GetCount();
            if (iGameSpeedNumTurnSegments <= 0) {
                iTurnCount = iYear;
            } else {
                int iAccumulatedMonths = 0;
                int iAccumulatedTurns = 0;
                int iI = 0;
                bool bFound = false;
                for (iI = 0; iI < iGameSpeedNumTurnSegments; ++iI) {
                    const GameCore::Definition::GameSpeed_TurnReference gameSpeedTurnRef = kGameSpeedTurns.At(static_cast<uint>(iI));
                    int iMonthIncrement = gameSpeedTurnRef->GetMonthIncrement();
                    const int iSegmentTurnCount = gameSpeedTurnRef->GetTurnsPerIncrement() * iMonthIncrement + iAccumulatedMonths;
                    iMonthIncrement = gameSpeedTurnRef->GetMonthIncrement();
                    if (iTurnMonthDelta <= iSegmentTurnCount) {
                        const int iMonthDivisor = iMonthIncrement > 0 ? iMonthIncrement : 1;
                        iTurnCount = iAccumulatedTurns + (iTurnMonthDelta - iAccumulatedMonths) / iMonthDivisor;
                        bFound = true;
                        break;
                    }
                    iAccumulatedMonths += gameSpeedTurnRef->GetTurnsPerIncrement() * iMonthIncrement;
                    iAccumulatedTurns += gameSpeedTurnRef->GetTurnsPerIncrement();
                }
                if (!bFound) {
                    const GameCore::Definition::GameSpeed_TurnReference gameSpeedTurnRef =
                        kGameSpeedTurns.At(static_cast<uint>(iGameSpeedNumTurnSegments - 1));
                    if (gameSpeedTurnRef) {
                        const int iMonthIncrement = gameSpeedTurnRef->GetMonthIncrement();
                        const int iMonthDivisor = iMonthIncrement > 0 ? iMonthIncrement : 1;
                        iTurnCount = iAccumulatedTurns + (iTurnMonthDelta - iAccumulatedMonths) / iMonthDivisor;
                    } else {
                        iTurnCount = iAccumulatedTurns;
                    }
                }
            }
        } else iTurnCount = 0;
        break;
    }
    case GameCore::CalendarTypes::CALENDAR_YEARS:
        iTurnCount = iYear;
        break;
    case GameCore::CalendarTypes::CALENDAR_BI_YEARLY:
        if (iNumMonths >= 2) iTurnCount = iTurnMonth / (iNumMonths / 2);
        iTurnCount += iYear;
        break;
    case GameCore::CalendarTypes::CALENDAR_SEASONS:
        if (iSeasonCount > 0) iTurnCount = iTurnMonth / iSeasonCount;
        else iTurnCount = 1;
        iTurnCount *= iYear;
        break;
    case GameCore::CalendarTypes::CALENDAR_MONTHS:
        iTurnCount = iTurnMonthDelta;
        break;
    default:
        iTurnCount = 0;
        break;
    }
    return iTurnCount + 1;
}

} // namespace GameCore::Game
