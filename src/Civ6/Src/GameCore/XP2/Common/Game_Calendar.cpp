#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Encoding.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Turn.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Calendar.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"

#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include <algorithm>

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Month.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Season.h"

#include <utility>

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

// Linux XP2 RVA 0x2964350
void Calendar::MakeYearStr(Localization::String & strString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave) {
    const int iTurnYear = GetTurnYearForGame(iGameTurn, eCalendar, eSpeed, eStartEra);

    if (iTurnYear < 0) {
        if (bSave) {
            String::Buffer<16u, (String::Encoding)0> szYearString;
            String::Buffer<16u, (String::Encoding)0> szTurnString;
            szYearString.Format("%04d", -iTurnYear);
            szTurnString.Format("%04d", iGameTurn);
            strString = Localization::Lookup("LOC_TIME_BC_SAVE");
            strString << szYearString.c_str() << szTurnString.c_str();
        } else {
            strString = Localization::Lookup("LOC_TIME_BC");
            strString << -iTurnYear;
        }
    } else if (iTurnYear > 0) {
        if (bSave) {
            String::Buffer<16u, (String::Encoding)0> szYearString;
            String::Buffer<16u, (String::Encoding)0> szTurnString;
            szYearString.Format("%04d", iTurnYear);
            szTurnString.Format("%04d", iGameTurn);
            strString = Localization::Lookup("LOC_TIME_AD_SAVE");
            strString << szYearString.c_str() << szTurnString.c_str();
        } else {
            strString = Localization::Lookup("LOC_TIME_AD");
            strString << iTurnYear;
        }
    } else {
        // There is no year 0.
        if (bSave) {
            String::Buffer<16u, (String::Encoding)0> szTurnString;
            szTurnString.Format("%04d", iGameTurn);
            strString = Localization::Lookup("LOC_TIME_AD_SAVE");
            strString << "0001" << szTurnString.c_str();
        } else {
            strString = Localization::Lookup("LOC_TIME_AD");
            strString << 1;
        }
    }
}

// Linux XP2 RVA 0x2964670
int Calendar::GetTurnYearForGame(int iGameTurn, GameCore::CalendarTypes eCalendar,
                                 GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra) {
    const int iNumMonths = GameCore::Definitions::GetMonthDefinitions().GetCount();
    const int iMonthCount = iNumMonths > 1 ? iNumMonths : 1;
    return GetTurnMonthForGame(iGameTurn, eCalendar, eSpeed, eStartEra) / iMonthCount;
}

// Linux XP2 RVA 0x2964bf0
int Calendar::GetTurnMonthForGame(int iGameTurn, GameCore::CalendarTypes eCalendar,
                                  GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra) {
    int iNumMonths = Definitions::GetMonthDefinitions().GetCount();
    int iNumSeasons = Definitions::GetSeasonDefinitions().GetCount();

    iNumMonths = iNumMonths > 1 ? iNumMonths : 1;
    iNumSeasons = iNumSeasons > 1 ? iNumSeasons : 1;

    int iTurnMonth = 0;
    int iTurnCount;
    int iI;

    // Turn 1 is the start of the calendar.
    if (iGameTurn > 0) iGameTurn--;

    eSpeed = Types::GetIndex(eSpeed);

    const int iStartYear = GetStartYear(eCalendar, eStartEra);
    iTurnMonth = iStartYear * iNumMonths;

    switch (eCalendar) {
    case CalendarTypes::CALENDAR_DEFAULT:
    case CalendarTypes::CALENDAR_STANDARD:
    case CalendarTypes::CALENDAR_STANDARD_FROM_START_ERA: {
        iTurnCount = 0;
        const Definition::GameSpeedCollection& kSpeeds = Definitions::GetGameSpeedDefinitions();
        const Definition::GameSpeedReference gameSpeedRef = kSpeeds.At(static_cast<uint>(
            eSpeed != GameSpeedTypes::NO_GAMESPEED ? eSpeed : static_cast<GameSpeedTypes>(0)));
        const Definition::GameSpeed_TurnReferenceCollection& kGameSpeedTurns = gameSpeedRef->GetGameSpeedTurnCollection();

        const int iGameSpeedNumTurnIncrements = kGameSpeedTurns.GetCount();

        for (iI = 0; iI < iGameSpeedNumTurnIncrements; iI++) {
            const Definition::GameSpeed_TurnReference gameSpeedTurnRef = kGameSpeedTurns.At(static_cast<uint>(iI));
            if (iGameTurn > iTurnCount + gameSpeedTurnRef->GetTurnsPerIncrement()) {
                iTurnMonth += gameSpeedTurnRef->GetMonthIncrement() * gameSpeedTurnRef->GetTurnsPerIncrement();
                iTurnCount += gameSpeedTurnRef->GetTurnsPerIncrement();
            } else {
                iTurnMonth += gameSpeedTurnRef->GetMonthIncrement() * (iGameTurn - iTurnCount);
                iTurnCount = iGameTurn;
                break;
            }
        }

        // Turns past the end of the table keep its last increment.
        if (iGameTurn > iTurnCount) {
            iTurnMonth += kGameSpeedTurns.At(static_cast<uint>(iGameSpeedNumTurnIncrements - 1))->GetMonthIncrement() *
                          (iGameTurn - iTurnCount);
        }
        break;
    }

    case CalendarTypes::CALENDAR_BI_YEARLY:
        iTurnMonth += iGameTurn * iNumMonths * 2;
        break;

    case CalendarTypes::CALENDAR_YEARS:
        iTurnMonth += iGameTurn * iNumMonths;
        break;

    case CalendarTypes::CALENDAR_SEASONS:
        iTurnMonth += (iGameTurn * iNumMonths) / iNumSeasons;
        break;

    case CalendarTypes::CALENDAR_MONTHS:
        iTurnMonth += iGameTurn;
        break;
    }

    return iTurnMonth;
}

// Linux XP2 RVA 0x2964df0
int Calendar::GetTurnFromDate(GameCore::CalendarTypes eCalendar, int iYear, int iMonth,
                              GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra) {
    int iNumMonths = GameCore::Definitions::GetMonthDefinitions().GetCount();
    int iNumSeasons = GameCore::Definitions::GetSeasonDefinitions().GetCount();
    if (iNumMonths <= 0) iNumMonths = 1;
    if (iNumSeasons <= 0) iNumSeasons = 1;
    int iTurnMonth = 0;
    int iTurnCount = 0;
    eSpeed = GameCore::Types::GetIndex(eSpeed);
    int iCalendarStartYear = GetStartYear(eCalendar, eStartEra);
    iMonth %= iNumMonths;
    if (iYear <= iCalendarStartYear) iYear = iCalendarStartYear;
    int iTurnMonthDelta = (iYear - iCalendarStartYear) * iNumMonths;

    switch (eCalendar) {
    case GameCore::CalendarTypes::CALENDAR_DEFAULT:
    case GameCore::CalendarTypes::CALENDAR_STANDARD:
    case GameCore::CalendarTypes::CALENDAR_STANDARD_FROM_START_ERA: {
        const GameCore::Definition::GameSpeedCollection & kSpeeds = GameCore::Definitions::GetGameSpeedDefinitions();
        const GameCore::Definition::GameSpeedReference gameSpeedRef = kSpeeds.At(static_cast<uint>(
            eSpeed != GameSpeedTypes::NO_GAMESPEED ? eSpeed : static_cast<GameSpeedTypes>(0)));
        if (gameSpeedRef != nullptr) {
            const GameCore::Definition::GameSpeed_TurnReferenceCollection & kGameSpeedTurns = gameSpeedRef->GetGameSpeedTurnCollection();
            const int iGameSpeedNumTurnSegments = kGameSpeedTurns.GetCount();
            bool bFound = false;
            for (int iI = 0; iI < iGameSpeedNumTurnSegments; ++iI) {
                const GameCore::Definition::GameSpeed_TurnReference gameSpeedTurnRef = kGameSpeedTurns.At(static_cast<uint>(iI));
                if (iTurnMonthDelta > iTurnMonth + gameSpeedTurnRef->GetMonthIncrement() *
                                                    gameSpeedTurnRef->GetTurnsPerIncrement()) {
                    iTurnMonth += gameSpeedTurnRef->GetMonthIncrement() * gameSpeedTurnRef->GetTurnsPerIncrement();
                    iTurnCount += gameSpeedTurnRef->GetTurnsPerIncrement();
                } else {
                    int iMonthIncrement = gameSpeedTurnRef->GetMonthIncrement();
                    if (iMonthIncrement <= 0) iMonthIncrement = 1;
                    int iSegmentTurnCount = (iTurnMonthDelta - iTurnMonth) / iMonthIncrement;
                    iTurnMonth += iSegmentTurnCount * iMonthIncrement;
                    iTurnCount += iSegmentTurnCount;
                    bFound = true;
                    break;
                }
            }
            if (!bFound) {
                if (iGameSpeedNumTurnSegments > 0) {
                    const GameCore::Definition::GameSpeed_TurnReference gameSpeedTurnRef =
                        kGameSpeedTurns.At(static_cast<uint>(iGameSpeedNumTurnSegments - 1));
                    if (gameSpeedTurnRef) {
                        int iMonthIncrement = gameSpeedTurnRef->GetMonthIncrement();
                        if (iMonthIncrement <= 0) iMonthIncrement = 1;
                        iTurnCount += (iTurnMonthDelta - iTurnMonth) / iMonthIncrement;
                    }
                } else {
                    iTurnCount = iYear - iCalendarStartYear;
                }
            }
        }
        break;
    }
    case GameCore::CalendarTypes::CALENDAR_YEARS:
        iTurnCount = iYear - iCalendarStartYear;
        break;
    case GameCore::CalendarTypes::CALENDAR_BI_YEARLY:
        iTurnCount = (iYear - iCalendarStartYear) + (iNumMonths / 2 > 0 ? iMonth / (iNumMonths / 2) : 0);
        break;
    case GameCore::CalendarTypes::CALENDAR_SEASONS:
        iTurnCount = (iYear - iCalendarStartYear) * (iNumSeasons > 0 ? iMonth / iNumSeasons : 1);
        break;
    case GameCore::CalendarTypes::CALENDAR_MONTHS:
        iTurnCount = iTurnMonthDelta;
        break;
    default:
        break;
    }
    return iTurnCount + 1;
}

// Linux XP2 RVA 0x29646c0
void Calendar::MakeDateStr(Localization::String& strString, int iGameTurn, CalendarTypes eCalendar,
                           GameSpeedTypes eSpeed, EraTypes eStartEra, bool bSave) {
    Localization::String strYearBuffer;
    Localization::String strWeekBuffer;

    MakeYearStr(strYearBuffer, iGameTurn, eCalendar, eSpeed, eStartEra, bSave);

    int iNumMonths = Definitions::GetMonthDefinitions().GetCount();
    int iNumSeasons = Definitions::GetSeasonDefinitions().GetCount();

    iNumMonths = iNumMonths > 1 ? iNumMonths : 1;
    iNumSeasons = iNumSeasons > 1 ? iNumSeasons : 1;

    if (iGameTurn <= 0) iGameTurn = 1;

    switch (eCalendar) {
    case CalendarTypes::CALENDAR_DEFAULT:
    case CalendarTypes::CALENDAR_STANDARD:
    case CalendarTypes::CALENDAR_STANDARD_FROM_START_ERA: {
        const int iTurnMonth = GetTurnMonthForGame(iGameTurn, eCalendar, eSpeed, eStartEra);
        if (0 == (GetTurnMonthForGame(iGameTurn + 1, eCalendar, eSpeed, eStartEra) - iTurnMonth) % iNumMonths) {
            strString = strYearBuffer;
        } else {
            const auto month = Definitions::GetMonthDefinitions().At((iGameTurn - 1) % iNumMonths);
            if (month) {
                const char* Descr = month->GetDescription();
                if (bSave) {
                    strString = strYearBuffer;
                    strString << Localization::Lookup(Descr).toUTF8();
                } else {
                    strString = Descr;
                    strString << ", " << strYearBuffer.toUTF8();
                }
            } else {
                strString = strYearBuffer.toUTF8();
            }
        }
        break;
    }

    case CalendarTypes::CALENDAR_YEARS:
    case CalendarTypes::CALENDAR_BI_YEARLY:
        strString = strYearBuffer;
        break;

    case CalendarTypes::CALENDAR_SEASONS: {
        const auto season = Definitions::GetSeasonDefinitions().At((iGameTurn - 1) % iNumSeasons);
        if (season) {
            const char* Descr = season->GetDescription();
            if (bSave) {
                strString = Localization::Lookup("LOC_TIME_MONTH_SAVE");
                strString << strYearBuffer.toUTF8() << Localization::Lookup(Descr).toUTF8();
            } else {
                strString = Localization::Lookup("LOC_TIME_MONTH");
                strString << strYearBuffer.toUTF8() << Localization::Lookup(Descr).toUTF8();
            }
        } else {
            strString = strYearBuffer.toUTF8();
        }
        break;
    }

    case CalendarTypes::CALENDAR_MONTHS: {
        const auto month = Definitions::GetMonthDefinitions().At((iGameTurn - 1) % iNumMonths);
        if (month) {
            const char* Descr = month->GetDescription();
            if (bSave) {
                strString = Localization::Lookup("LOC_TIME_MONTH_SAVE");
                strString << strYearBuffer.toUTF8() << Localization::Lookup(Descr).toUTF8();
            } else {
                strString = Localization::Lookup("LOC_TIME_MONTH");
                strString << strYearBuffer.toUTF8() << Localization::Lookup(Descr).toUTF8();
            }
        } else {
            strString = strYearBuffer.toUTF8();
        }
        break;
    }
    }
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x29651b0
template Localization::String& operator<<(Localization::String&, const char (&)[3]);

// Linux XP2 RVA 0x2965140
template Localization::String& operator<<(Localization::String&, const char (&)[5]);
