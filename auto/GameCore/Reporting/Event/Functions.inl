#pragma once
#include "GameCore/Reporting/Event/Functions.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Reporting/Value.inl"
#include "Localization/String.hpp"
#include "EASTL/vector.h"
namespace GameCore::Reporting::Event {
inline bool IsSuspended() {
    return Context::Globals::IsUnserializing();
}
}
namespace GameCore::Reporting::Event {
inline int Send(Type kEvent, const Player::ComponentID& kID1, const Player::ComponentID& kID2, int iData1, int iData2, int iData3) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    AddIDs(kID1, kID2, kParameters);
    kParameters.SetVariant(0xd6fcf3e4, iData1);
    kParameters.SetVariant(0xa1fbc372, iData2);
    kParameters.SetVariant(0x38f292c8, iData3);
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}
}
namespace GameCore::Reporting::Event {
inline int Send(Type kEvent, const Player::ComponentID& kID, const PlotCoord& kPosition, Localization::String& szMessage, int iData1, int iData2) {
    if (!IsEnabled() || IsSuspended()) return -1;
    ParameterMap kParameters;
    kParameters.SetVariant(0xa1e5a149, kEvent.m_hSubType);
    AddID(kID, kParameters);
    kParameters.SetVariant(0x8c468e3c, kPosition, ::Data::VariantValueType(0), 0x1000000);
    kParameters.SetVariant(0xc4d568d1, szMessage.toUTF8());
    kParameters.SetVariant(0xd6fcf3e4, iData1);
    kParameters.SetVariant(0xa1fbc372, iData2);
    Cache::Dispatcher::Send(kEvent.m_hType, &kParameters);
    return Context::Globals::GetEngineUtility()->SendEvent(kEvent.m_hType, kParameters);
}
}
