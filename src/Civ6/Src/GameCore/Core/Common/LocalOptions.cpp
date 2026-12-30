#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_LocalOptions.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUtility.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

namespace GameCore::LocalOptions {
inline const MapType& GetLocalOptions() {
    return Context::Globals::GetEngineUtility()->GetLocalOptions();
}
}

namespace GameCore::LocalOptions {

// Linux XP2 RVA 0x2a415d0
const MapType& GetLocalOptions(uint uiKey) {
    return Context::Globals::GetEngineUtility()->GetLocalOptions(uiKey);
}

} // namespace GameCore::LocalOptions
