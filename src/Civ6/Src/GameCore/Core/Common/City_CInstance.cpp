#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

namespace GameCore::City {

// Linux XP2 RVA 0x286d0b0
CInstance::CInstance()
    : IInstance(), m_bDelayedDeath(AutoVariableString("m_bDelayedDeath"), m_syncArchive, false, false) {}

} // namespace GameCore::City

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Serialization_STL.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"
#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"
#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

namespace GameCore::City {
CInstance::~CInstance() = default;
}
