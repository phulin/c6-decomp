#if AU < 2
#include "Data/TypedVariantKeyedContainer.inl"
#include "Data/VariantType.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Context/Configuration.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Context/EditGame.inl"
#include "GameCore/Context/ScriptSystem.inl"
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "String/PaletteAllocator.inl"
#endif
#if AU < 3
#include "auto/GameCore/Context/Globals.inl"
#include "auto/GameCore/Events/CacheEventStreamID.inl"
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "auto/GameCore/Interfaces/IEngineUtility1.inl"
#endif
