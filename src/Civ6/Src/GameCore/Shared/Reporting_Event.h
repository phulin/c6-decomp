#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Reporting::Event {

struct Type {
    uint m_hType;
    uint m_hSubType;
    // XP2 declaration 0x2021020
    Type(uint hType);
    // XP2 declaration 0x206dd00
    Type(uint hType, uint hSubType);
};

} // namespace GameCore::Reporting::Event

namespace Data { class TypedVariantMap; }

namespace GameCore::Reporting::Event {

using ParameterMap = ::Data::TypedVariantMap;

// Linux XP2 RVA 0x2021020
inline Type::Type(uint hType) {
    m_hType = hType;
    m_hSubType = 0;
}

// Linux XP2 RVA 0x206dd00
inline Type::Type(uint hType, uint hSubType) {
    m_hType = hType;
    m_hSubType = hSubType;
}

} // namespace GameCore::Reporting::Event

namespace Data { class TypedVariantVectorMap; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Reporting::Event { struct Type; }
namespace GameCore::Reporting { class Value; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

namespace GameCore::Reporting::Event {

// XP2 declaration 0x2d491a0
void AddID(const GameCore::Player::ComponentID & kID, GameCore::Reporting::Event::ParameterMap & kParameters);
// XP2 declaration 0x2d49230
void AddIDs(const GameCore::Player::ComponentID & kID1, const GameCore::Player::ComponentID & kID2, GameCore::Reporting::Event::ParameterMap & kParameters);
// XP2 declaration 0x2d49410
void AddLocation(const GameCore::PlotCoord & kLocation, GameCore::Reporting::Event::ParameterMap & kParameters);
// XP2 declaration 0x2d493f0
void AddLocation(const GameCore::PlotCoord & kLocation, uint uiLocationID, GameCore::Reporting::Event::ParameterMap & kParameters);
// XP2 declaration 0x2d4b1c0
void BeginBlock(uint hEvent);
// XP2 declaration 0x2d49170
bool Enable(bool bState);
// XP2 declaration 0x2d4b1f0
void EndBlock(uint hEvent);
// XP2 declaration 0x2d49180
bool IsEnabled();
// XP2 declaration 0x2d4b230
bool IsInBlock(uint hEvent);
// XP2 declaration 0x2d49190
bool IsSuspended();
// XP2 declaration 0x2d49430
int Send(GameCore::Reporting::Event::Type kEvent);
// XP2 declaration 0x2d4a8e0
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::Reporting::Value & kValue);
// XP2 declaration 0x2d4a9a0
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::Reporting::Value & kValue0, const GameCore::Reporting::Value & kValue1);
// XP2 declaration 0x2d4aa90
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::Reporting::Value & kValue0, const GameCore::Reporting::Value & kValue1, const GameCore::Reporting::Value & kValue2);
// XP2 declaration 0x2d4aba0
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::Reporting::Value & kValue0, const GameCore::Reporting::Value & kValue1, const GameCore::Reporting::Value & kValue2, const GameCore::Reporting::Value & kValue3);
// XP2 declaration 0x2d4acf0
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::Reporting::Value & kValue0, const GameCore::Reporting::Value & kValue1, const GameCore::Reporting::Value & kValue2, const GameCore::Reporting::Value & kValue3, const GameCore::Reporting::Value & kValue4);
// XP2 declaration 0x2d4ae60
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::Reporting::Value & kValue0, const GameCore::Reporting::Value & kValue1, const GameCore::Reporting::Value & kValue2, const GameCore::Reporting::Value & kValue3, const GameCore::Reporting::Value & kValue4, const GameCore::Reporting::Value & kValue5);
// XP2 declaration 0x2d4b000
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::Reporting::Value & kValue0, const GameCore::Reporting::Value & kValue1, const GameCore::Reporting::Value & kValue2, const GameCore::Reporting::Value & kValue3, const GameCore::Reporting::Value & kValue4, const GameCore::Reporting::Value & kValue5, const GameCore::Reporting::Value & kValue6);
// XP2 declaration 0x2d494d0
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::Player::ComponentID & kID);
// XP2 declaration 0x2d498f0
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::Player::ComponentID & kID, GameCore::FixedPoint xData);
// XP2 declaration 0x2d49920
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::Player::ComponentID & kID, const GameCore::PlotCoord & kPosition);
// XP2 declaration 0x2d4a590
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::Player::ComponentID & kID, const GameCore::PlotCoord & kPosition, Localization::String & szMessage);
// XP2 declaration 0x2d4a7b0
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::Player::ComponentID & kID, const GameCore::PlotCoord & kPosition, Localization::String & szMessage, float fData1, float fData2);
// XP2 declaration 0x2d4a680
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::Player::ComponentID & kID, const GameCore::PlotCoord & kPosition, Localization::String & szMessage, int iData1, int iData2);
// XP2 declaration 0x2d49ca0
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::Player::ComponentID & kID, const GameCore::PlotCoord & kPosition, int iData1, int iData2);
// XP2 declaration 0x2d49d90
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::Player::ComponentID & kID, const GameCore::PlotCoord & kPosition, int iData1, int iData2, int iData3);
// XP2 declaration 0x2d499f0
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::Player::ComponentID & kID1, const GameCore::Player::ComponentID & kID2);
// XP2 declaration 0x2d49ab0
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::Player::ComponentID & kID1, const GameCore::Player::ComponentID & kID2, int iData1, int iData2);
// XP2 declaration 0x2d49b90
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::Player::ComponentID & kID1, const GameCore::Player::ComponentID & kID2, int iData1, int iData2, int iData3);
// XP2 declaration 0x2d49820
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::Player::ComponentID & kID, float fData);
// XP2 declaration 0x2d49580
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::Player::ComponentID & kID, int iData);
// XP2 declaration 0x2d49650
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::Player::ComponentID & kID, int iData1, int iData2);
// XP2 declaration 0x2d49730
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::Player::ComponentID & kID, int iData1, int iData2, int iData3);
// XP2 declaration 0x2d4a120
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::PlotCoord & kPosition);
// XP2 declaration 0x2d4a1d0
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::PlotCoord & kPosition, int iData);
// XP2 declaration 0x2d4a2b0
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::PlotCoord & kPosition, int iData1, int iData2);
// XP2 declaration 0x2d4a3a0
int Send(GameCore::Reporting::Event::Type kEvent, const GameCore::PlotCoord & kPosition, int iData1, int iData2, int iData3);
// XP2 declaration 0x2d49ec0
int Send(GameCore::Reporting::Event::Type kEvent, int iData);
// XP2 declaration 0x2d49f70
int Send(GameCore::Reporting::Event::Type kEvent, int iData1, int iData2);
// XP2 declaration 0x2d4a040
int Send(GameCore::Reporting::Event::Type kEvent, int iData1, int iData2, int iData3);
// XP2 declaration 0x2d4a4b0
int Send(uint hEventType, const GameCore::Reporting::Event::ParameterMap & kParameters);
// XP2 declaration 0x2d4a500
int Send(uint hEventType, const ::Data::TypedVariantVectorMap & kParameters);

} // namespace GameCore::Reporting::Event

namespace Data { class TypedVariantMap; }
namespace Localization { class String; }

#include "CivTech/Libs/DataVariant/Data_Variant.h"

namespace GameCore::Reporting {

// XP2 declaration 0x2d4c8e0
void AddString(::Data::TypedVariantMap & kMap, const char * pszKey, const Localization::String & kString);
// XP2 declaration 0x2d4c7f0
void AddString(::Data::TypedVariantMap & kMap, ::Data::VariantKey eKey, const Localization::String & kString);
// XP2 declaration 0x2d4c7b0
void SetString(::Data::TypedVariantMap & kMap, const char * pszKey, const Localization::String & kString);
// XP2 declaration 0x2d4c740
void SetString(::Data::TypedVariantMap & kMap, ::Data::VariantKey eKey, const Localization::String & kString);

} // namespace GameCore::Reporting

namespace GameCore::Player { class ComponentID; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_StatusTypes.h"

namespace GameCore::Reporting::Status {

// XP2 declaration 0x2d4c300
bool Enable(bool bState);
// XP2 declaration 0x2d4c310
bool IsEnabled();
// XP2 declaration 0x2d4c320
bool IsSuspended();
// XP2 declaration 0x2d4c590
void Send(GameCore::Reporting::Status::StatusTypes eType, uint uiParentEventID, GameCore::PlayerTypes ePerspectivePlayer, GameCore::GossipTypes eSubType, Localization::String & szMessage);
// XP2 declaration 0x2d4c660
void Send(GameCore::Reporting::Status::StatusTypes eType, uint uiParentEventID, GameCore::PlayerTypes ePerspectivePlayer, const GameCore::Player::ComponentID & kID, Localization::String & szMessage);
// XP2 declaration 0x2d4c4d0
void Send(GameCore::Reporting::Status::StatusTypes eType, uint uiParentEventID, GameCore::PlayerTypes ePerspectivePlayer, Localization::String & szMessage);
// XP2 declaration 0x2d4c3e0
void Send(uint uiParentEventID, GameCore::PlayerTypes ePerspectivePlayer, const GameCore::Player::ComponentID & kID, Localization::String & szMessage);
// XP2 declaration 0x2d4c330
void Send(uint uiParentEventID, GameCore::PlayerTypes ePerspectivePlayer, Localization::String & szMessage);

} // namespace GameCore::Reporting::Status
