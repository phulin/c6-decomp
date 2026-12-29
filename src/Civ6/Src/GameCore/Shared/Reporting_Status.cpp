#include "Reconstruction/inc/GameCore/Reporting/Status/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/GameCore/Interfaces/IEngineUtility1.inl"

namespace GameCore::Reporting::Status {

static bool ms_bEnabled = true;

// Linux XP2 RVA 0x2d4c300
bool Enable(bool state) {
    return std::exchange(ms_bEnabled, state);
}

// Linux XP2 RVA 0x2d4c310
bool IsEnabled() {
    return ms_bEnabled;
}

// Linux XP2 RVA 0x2d4c330
void Send(uint parentEventId, PlayerTypes player, Localization::String& message) {
    if (!IsEnabled() || IsSuspended()) return;

    Data::TypedVariantMap status;
    status.SetVariant(0xf06a2af2u, static_cast<unsigned int>(player));
    status.SetVariant(0xc4d568d1u, message.toUTF8());
    status.SetVariant(0x0b7da8dau, static_cast<unsigned int>(StatusTypes::DEFAULT));
    Context::Globals::GetEngineUtility()->SendStatus(parentEventId, player, status);
}

// Linux XP2 RVA 0x2d4c590
void Send(StatusTypes type, uint parentEventId, PlayerTypes player, GossipTypes subtype, Localization::String& message) {
    if (!IsEnabled() || IsSuspended()) return;

    Data::TypedVariantMap status;
    status.SetVariant(0xf06a2af2u, static_cast<unsigned int>(player));
    status.SetVariant(0xc4d568d1u, message.toUTF8());
    status.SetVariant(0x0b7da8dau, static_cast<unsigned int>(type));
    status.SetVariant(0xa1e5a149u, static_cast<int>(subtype));
    Context::Globals::GetEngineUtility()->SendStatus(parentEventId, player, status);
}

// Linux XP2 RVA 0x2d4c320
bool IsSuspended() {
    return Context::Globals::IsUnserializing();
}

} // namespace GameCore::Reporting::Status
