#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Reporting::Event {

using BlockTypes = eastl::vector<unsigned int, eastl::allocator>;

} // namespace GameCore::Reporting::Event

#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
#include "Reconstruction/inc/Localization/String.hpp"
#include "EASTL/vector.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/GameCore/Interfaces/IEngineUtility1.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Event/Functions.inl"

namespace GameCore::Reporting::Event {

static bool ms_bEnabled = true;

// Linux XP2 RVA 0x2d49170
bool Enable(bool state) {
    return std::exchange(ms_bEnabled, state);
}

// Linux XP2 RVA 0x2d49180
bool IsEnabled() {
    return ms_bEnabled;
}

// Linux XP2 RVA 0x2d491a0
void AddID(const Player::ComponentID& id, ParameterMap& parameters) {
    if (id.GetType() == Player::ComponentID::UNIT)
        parameters.SetVariant(0xf0548bb7, id, ::Data::VariantValueType(0x400), 0x1000000);
    else if (id.GetType() == Player::ComponentID::CITY)
        parameters.SetVariant(0x23739f42, id, ::Data::VariantValueType(0x400), 0x1000000);
    else if (id.GetType() == Player::ComponentID::DISTRICT)
        parameters.SetVariant(0xf343dc5a, id, ::Data::VariantValueType(0x400), 0x1000000);
    else if (id.GetType() == Player::ComponentID::PLAYER_NOTIFICATION)
        parameters.SetVariant(0xeab69e5a, id, ::Data::VariantValueType(0x400), 0x1000000);
    else if (id.GetType() == Player::ComponentID::FORMATION)
        parameters.SetVariant(0xb4f9542d, id, ::Data::VariantValueType(0x400), 0x1000000);
}

// Linux XP2 RVA 0x2d49230
void AddIDs(const Player::ComponentID& first, const Player::ComponentID& second, ParameterMap& parameters) {
    using ID = Player::ComponentID;
    const auto type = ::Data::VariantValueType(0x400);
    uint unit = 0xf0548bb7;
    uint city = 0x23739f42;
    uint district = 0xf343dc5a;
    if (first.GetType() == ID::UNIT) {
        parameters.SetVariant(unit, first, type, 0x1000000);
        unit = 0x8753bb21;
    } else if (first.GetType() == ID::CITY) {
        parameters.SetVariant(city, first, type, 0x1000000);
        city = 0x5474afd4;
    } else if (first.GetType() == ID::DISTRICT) {
        parameters.SetVariant(district, first, type, 0x1000000);
        district = 0x8444eccc;
    } else if (first.GetType() == ID::PLAYER_NOTIFICATION) {
        parameters.SetVariant(0xeab69e5a, first, type, 0x1000000);
    } else if (first.GetType() == ID::IMPROVEMENT) {
        parameters.SetVariant(0x064207e2, first, type, 0x1000000);
    }
    if (second.GetType() == ID::UNIT) parameters.SetVariant(unit, second, type, 0x1000000);
    else if (second.GetType() == ID::CITY) parameters.SetVariant(city, second, type, 0x1000000);
    else if (second.GetType() == ID::DISTRICT) parameters.SetVariant(district, second, type, 0x1000000);
}

// Linux XP2 RVA 0x2d493f0
void AddLocation(const PlotCoord& location, uint key, ParameterMap& parameters) {
    parameters.SetVariant(key, location, ::Data::VariantValueType(0), 0x1000000);
}

// Linux XP2 RVA 0x2d49410
void AddLocation(const PlotCoord& location, ParameterMap& parameters) {
    parameters.SetVariant(0x8c468e3c, location, ::Data::VariantValueType(0), 0x1000000);
}

// The original reporting block stack is process-wide.
static eastl::vector<uint> ms_kInBlock;

// Linux XP2 RVA 0x2d49430
int Send(Type kEvent) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d494d0
int Send(Type kEvent, const Player::ComponentID& kID) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    AddID(kID, kParameters);
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d49580
int Send(Type kEvent, const Player::ComponentID& kID, int iData) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    AddID(kID, kParameters);
    kParameters.SetVariant(0xd6fcf3e4, iData);
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d49650
int Send(Type kEvent, const Player::ComponentID& kID, int iData1, int iData2) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    AddID(kID, kParameters);
    kParameters.SetVariant(0xd6fcf3e4, iData1);
    kParameters.SetVariant(0xa1fbc372, iData2);
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d49730
int Send(Type kEvent, const Player::ComponentID& kID, int iData1, int iData2, int iData3) {
    int iResult = -1;
    if (IsEnabled() && !IsSuspended()) {
        ParameterMap kParameters;
        kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
        AddID(kID, kParameters);
        kParameters.SetVariant(0xd6fcf3e4, iData1);
        kParameters.SetVariant(0xa1fbc372, iData2);
        kParameters.SetVariant(0x38f292c8, iData3);
        Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
        iResult = Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
    }
    return iResult;
}

// Linux XP2 RVA 0x2d49820
int Send(Type kEvent, const Player::ComponentID& kID, float fData) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    AddID(kID, kParameters);
    kParameters.SetVariant(0xd6fcf3e4, fData);
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d498f0
int Send(Type kEvent, const Player::ComponentID& kID, FixedPoint xData) {
    return Send(kEvent, kID, xData.AsFloat());
}

// Linux XP2 RVA 0x2d49920
int Send(Type kEvent, const Player::ComponentID& kID, const PlotCoord& kPosition) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    AddID(kID, kParameters);
    kParameters.SetVariant(0x8c468e3c, kPosition, ::Data::VariantValueType(0), 0x1000000);
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d499f0
int Send(Type kEvent, const Player::ComponentID& kID1, const Player::ComponentID& kID2) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    AddIDs(kID1, kID2, kParameters);
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d49ab0
int Send(Type kEvent, const Player::ComponentID& kID1, const Player::ComponentID& kID2, int iData1, int iData2) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    AddIDs(kID1, kID2, kParameters);
    kParameters.SetVariant(0xd6fcf3e4, iData1);
    kParameters.SetVariant(0xa1fbc372, iData2);
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d49ca0
int Send(Type kEvent, const Player::ComponentID& kID, const PlotCoord& kPosition, int iData1, int iData2) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    AddID(kID, kParameters);
    kParameters.SetVariant(0x8c468e3c, kPosition, ::Data::VariantValueType(0), 0x1000000);
    kParameters.SetVariant(0xd6fcf3e4, iData1);
    kParameters.SetVariant(0xa1fbc372, iData2);
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d49d90
int Send(Type kEvent, const Player::ComponentID& kID, const PlotCoord& kPosition, int iData1, int iData2, int iData3) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    AddID(kID, kParameters);
    kParameters.SetVariant(0x8c468e3c, kPosition, ::Data::VariantValueType(0), 0x1000000);
    kParameters.SetVariant(0xd6fcf3e4, iData1);
    kParameters.SetVariant(0xa1fbc372, iData2);
    kParameters.SetVariant(0x38f292c8, iData3);
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d49ec0
int Send(Type kEvent, int iData) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    kParameters.SetVariant(0xd6fcf3e4, iData);
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d49f70
int Send(Type kEvent, int iData1, int iData2) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    kParameters.SetVariant(0xd6fcf3e4, iData1);
    kParameters.SetVariant(0xa1fbc372, iData2);
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d4a040
int Send(Type kEvent, int iData1, int iData2, int iData3) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    kParameters.SetVariant(0xd6fcf3e4, iData1);
    kParameters.SetVariant(0xa1fbc372, iData2);
    kParameters.SetVariant(0x38f292c8, iData3);
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d4a120
int Send(Type kEvent, const PlotCoord& kPosition) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    kParameters.SetVariant(0x8c468e3c, kPosition, ::Data::VariantValueType(0), 0x1000000);
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d4a1d0
int Send(Type kEvent, const PlotCoord& kPosition, int iData) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    kParameters.SetVariant(0x8c468e3c, kPosition, ::Data::VariantValueType(0), 0x1000000);
    kParameters.SetVariant(0xd6fcf3e4, iData);
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d4a2b0
int Send(Type kEvent, const PlotCoord& kPosition, int iData1, int iData2) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    kParameters.SetVariant(0x8c468e3c, kPosition, ::Data::VariantValueType(0), 0x1000000);
    kParameters.SetVariant(0xd6fcf3e4, iData1);
    kParameters.SetVariant(0xa1fbc372, iData2);
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d4a3a0
int Send(Type kEvent, const PlotCoord& kPosition, int iData1, int iData2, int iData3) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    kParameters.SetVariant(0x8c468e3c, kPosition, ::Data::VariantValueType(0), 0x1000000);
    kParameters.SetVariant(0xd6fcf3e4, iData1);
    kParameters.SetVariant(0xa1fbc372, iData2);
    kParameters.SetVariant(0x38f292c8, iData3);
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d4a4b0
int Send(uint hEventType, const ParameterMap& kParameters) {
    if (!IsEnabled() || IsSuspended()) return -1;
    Cache::Dispatcher::Send(hEventType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(hEventType, kParameters);
}

// Linux XP2 RVA 0x2d4a500
int Send(uint hEventType, const ::Data::TypedVariantVectorMap& kValues) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters = kValues;
    Cache::Dispatcher::Send(hEventType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(hEventType, kParameters);
}

// Linux XP2 RVA 0x2d4a590
int Send(Type kEvent, const Player::ComponentID& kID, const PlotCoord& kPosition, Localization::String& szMessage) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    AddID(kID, kParameters);
    kParameters.SetVariant(0x8c468e3c, kPosition, ::Data::VariantValueType(0), 0x1000000);
    kParameters.SetVariant(0xc4d568d1, szMessage.toUTF8());
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d4a7b0
int Send(Type kEvent, const Player::ComponentID& kID, const PlotCoord& kPosition, Localization::String& szMessage, float fData1, float fData2) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    AddID(kID, kParameters);
    kParameters.SetVariant(0x8c468e3c, kPosition, ::Data::VariantValueType(0), 0x1000000);
    kParameters.SetVariant(0xc4d568d1, szMessage.toUTF8());
    kParameters.SetVariant(0xd6fcf3e4, fData1);
    kParameters.SetVariant(0xa1fbc372, fData2);
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d4a8e0
int Send(Type kEvent, const Value& kValue) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    kParameters.SetVariant(kValue.GetKey(), kValue.GetValue());
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d4a9a0
int Send(Type kEvent, const Value& kValue0, const Value& kValue1) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    kParameters.SetVariant(kValue0.GetKey(), kValue0.GetValue());
    kParameters.SetVariant(kValue1.GetKey(), kValue1.GetValue());
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d4aa90
int Send(Type kEvent, const Value& kValue0, const Value& kValue1, const Value& kValue2) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    kParameters.SetVariant(kValue0.GetKey(), kValue0.GetValue());
    kParameters.SetVariant(kValue1.GetKey(), kValue1.GetValue());
    kParameters.SetVariant(kValue2.GetKey(), kValue2.GetValue());
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d4aba0
int Send(Type kEvent, const Value& kValue0, const Value& kValue1, const Value& kValue2, const Value& kValue3) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    kParameters.SetVariant(kValue0.GetKey(), kValue0.GetValue());
    kParameters.SetVariant(kValue1.GetKey(), kValue1.GetValue());
    kParameters.SetVariant(kValue2.GetKey(), kValue2.GetValue());
    kParameters.SetVariant(kValue3.GetKey(), kValue3.GetValue());
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d4acf0
int Send(Type kEvent, const Value& kValue0, const Value& kValue1, const Value& kValue2, const Value& kValue3, const Value& kValue4) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    kParameters.SetVariant(kValue0.GetKey(), kValue0.GetValue());
    kParameters.SetVariant(kValue1.GetKey(), kValue1.GetValue());
    kParameters.SetVariant(kValue2.GetKey(), kValue2.GetValue());
    kParameters.SetVariant(kValue3.GetKey(), kValue3.GetValue());
    kParameters.SetVariant(kValue4.GetKey(), kValue4.GetValue());
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d4ae60
int Send(Type kEvent, const Value& kValue0, const Value& kValue1, const Value& kValue2, const Value& kValue3, const Value& kValue4, const Value& kValue5) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    kParameters.SetVariant(kValue0.GetKey(), kValue0.GetValue());
    kParameters.SetVariant(kValue1.GetKey(), kValue1.GetValue());
    kParameters.SetVariant(kValue2.GetKey(), kValue2.GetValue());
    kParameters.SetVariant(kValue3.GetKey(), kValue3.GetValue());
    kParameters.SetVariant(kValue4.GetKey(), kValue4.GetValue());
    kParameters.SetVariant(kValue5.GetKey(), kValue5.GetValue());
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d4b000
int Send(Type kEvent, const Value& kValue0, const Value& kValue1, const Value& kValue2, const Value& kValue3, const Value& kValue4, const Value& kValue5, const Value& kValue6) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    kParameters.SetVariant(kValue0.GetKey(), kValue0.GetValue());
    kParameters.SetVariant(kValue1.GetKey(), kValue1.GetValue());
    kParameters.SetVariant(kValue2.GetKey(), kValue2.GetValue());
    kParameters.SetVariant(kValue3.GetKey(), kValue3.GetValue());
    kParameters.SetVariant(kValue4.GetKey(), kValue4.GetValue());
    kParameters.SetVariant(kValue5.GetKey(), kValue5.GetValue());
    kParameters.SetVariant(kValue6.GetKey(), kValue6.GetValue());
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}

// Linux XP2 RVA 0x2d4b1c0
void BeginBlock(uint hEvent) {
    ms_kInBlock.push_back(hEvent);
    Context::Globals::GetEngineUtility()->BeginReportingBlock(hEvent);
}

// Linux XP2 RVA 0x2d4b1f0
void EndBlock(uint hEvent) {
    if (ms_kInBlock.size() == 0) return;
    ms_kInBlock.pop_back();
    Context::Globals::GetEngineUtility()->EndReportingBlock(hEvent);
}

// Linux XP2 RVA 0x2d4b230
bool IsInBlock(uint hEvent) {
    for (const uint& uiBlock : ms_kInBlock)
        if (hEvent == uiBlock) return true;
    return false;
}

// Linux XP2 RVA 0x2d49190
bool IsSuspended() {
    return Context::Globals::IsUnserializing();
}

} // namespace GameCore::Reporting::Event
