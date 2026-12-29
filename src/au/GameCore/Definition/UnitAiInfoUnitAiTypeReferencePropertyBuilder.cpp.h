#if AU < 2
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.parts/UnitAiInfoHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.parts/UnitAiType.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_ptr64.parts/Storage.inl"
#include "CivTech/Libs/Types/Types_ptr64.parts/ptr64.inl"
#endif
#if AU < 3
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/IProperties.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.parts/UnitAiInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.parts/UnitAiInfoUnitAiTypeReferencePropertyBuilder.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.parts/UnitAiType.auto.inl"
#endif
