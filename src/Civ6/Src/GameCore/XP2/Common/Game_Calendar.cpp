#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Encoding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Turn.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Calendar.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.parts/GameSpeed.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.parts/StartEra.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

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
    const int iMonthCount = iNumMonths >= 1 ? iNumMonths : 1;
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
            eSpeed == GameSpeedTypes::NO_GAMESPEED ? static_cast<GameSpeedTypes>(0) : eSpeed));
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

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x2964350
void Calendar::MakeYearStr(Localization::String & strString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave) {
    const auto turnYearForGame = GetTurnYearForGame(iGameTurn, eCalendar, eSpeed, eStartEra);
    if (turnYearForGame >= 0) {
        if (turnYearForGame != 0) {
            if (bSave) {
                String::Buffer<16u, (String::Encoding)0> buffer;
                String::Buffer<16u, (String::Encoding)0> buffer2;
                buffer.Format("%04d", turnYearForGame);
                buffer2.Format("%04d", iGameTurn);
                strString = Localization::Lookup("LOC_TIME_AD_SAVE");
                (strString << buffer.c_str()) << buffer2.c_str();
                return;
            }
            strString = Localization::Lookup("LOC_TIME_AD");
            strString << turnYearForGame;
            return;
        }
        if (bSave) {
            String::Buffer<16u, (String::Encoding)0> buffer3;
            buffer3.Format("%04d", iGameTurn);
            strString = Localization::Lookup("LOC_TIME_AD_SAVE");
            (strString << "0001") << buffer3.c_str();
            return;
        }
        strString = Localization::Lookup("LOC_TIME_AD");
        const int version = 1;
        strString << version;
        return;
    }
    if (bSave) {
        String::Buffer<16u, (String::Encoding)0> buffer4;
        String::Buffer<16u, (String::Encoding)0> buffer5;
        buffer4.Format("%04d", -turnYearForGame);
        buffer5.Format("%04d", iGameTurn);
        strString = Localization::Lookup("LOC_TIME_BC_SAVE");
        (strString << buffer4.c_str()) << buffer5.c_str();
        return;
    }
    strString = Localization::Lookup("LOC_TIME_BC");
    strString << -turnYearForGame;
}

} // namespace GameCore::Game

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Month.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Season.h"
namespace GameCore::Game {

void Calendar::MakeDateStr(Localization::String& out, int turn, CalendarTypes calendar,
                           GameSpeedTypes speed, EraTypes era, bool save) {
    Localization::String year;
    MakeYearStr(year, turn, calendar, speed, era, save);
    const auto& months = Definitions::GetMonthDefinitions();
    const auto& seasons = Definitions::GetSeasonDefinitions();
    const int monthCount = months.GetCount() > 0 ? months.GetCount() : 1;
    const int seasonCount = seasons.GetCount() > 0 ? seasons.GetCount() : 1;
    const int current = turn > 0 ? turn : 1;
    switch (calendar) {
    case CalendarTypes::CALENDAR_BI_YEARLY:
    case CalendarTypes::CALENDAR_YEARS:
        out = year;
        break;
    case CalendarTypes::CALENDAR_DEFAULT:
    case CalendarTypes::CALENDAR_STANDARD:
    case CalendarTypes::CALENDAR_STANDARD_FROM_START_ERA: {
        int start = GetTurnMonthForGame(current, calendar, speed, era);
        int next = GetTurnMonthForGame(current + 1, calendar, speed, era);
        if ((next - start) % monthCount == 0) {
            out = year;
            break;
        }
        const auto* month = months.At((current - 1) % monthCount);
        if (!month) out = year.toUTF8();
        else if (save) {
            out = year;
            auto name = Localization::Lookup(month->GetDescription());
            out << name.toUTF8();
        } else {
            out = month->GetDescription();
            out << ", " << year.toUTF8();
        }
        break;
    }
    case CalendarTypes::CALENDAR_MONTHS:
    case CalendarTypes::CALENDAR_SEASONS: {
        const char* key = nullptr;
        if (calendar == CalendarTypes::CALENDAR_MONTHS) {
            const auto* month = months.At((current - 1) % monthCount);
            if (month) key = month->GetDescription();
        } else {
            const auto* season = seasons.At((current - 1) % seasonCount);
            if (season) key = season->GetDescription();
        }
        if (!key) out = year.toUTF8();
        else {
            out = Localization::Lookup(save ? "LOC_TIME_MONTH_SAVE" : "LOC_TIME_MONTH");
            auto name = Localization::Lookup(key);
            out << year.toUTF8() << name.toUTF8();
        }
        break;
    }
    }
}

} // namespace GameCore::Game
#endif
