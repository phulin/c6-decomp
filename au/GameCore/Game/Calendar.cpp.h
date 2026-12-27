#if AU < 2
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/StartEra.inl"
#include "GameCore/Definition/UnitAiInfoCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Types/Functions.inl"
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "String/Base.inl"
#include "String/BasicT.inl"
#include "String/Buffer.inl"
#include "String/TempT.inl"
#include "Types/Ptr64Support/Storage.inl"
#include "Types/ptr64.inl"
#endif
#if AU < 3
#include "auto/GameCore/Definition/GameSpeed.inl"
#include "auto/GameCore/Definition/GameSpeed_Turn.inl"
#include "auto/GameCore/Definition/IProperties.inl"
#include "auto/GameCore/Definition/StartEra.inl"
#include "auto/GameCore/Definitions/Functions.inl"
#include "auto/GameCore/Utilities/Functions.inl"
#endif
