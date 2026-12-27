#if AU < 3
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/Map/SparseComponentIDGridEntry.hpp"
#include "GameCore/Reflection/ReflectionEntry.hpp"
#include "GameCore/Reflection/ReflectionFieldEntry.hpp"
#include "GameCore/Reflection/ReflectionGroup.hpp"
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "Data/VariantValue.inl"
#include "Data/TypedVariant.inl"
#include "Data/TypedVariantKeyedContainer.inl"
#include "Data/TypedVariantMap.inl"
#include "Data/VariantType.inl"
#include "GameCore/Configuration/Game/Instance.inl"
#include "GameCore/Configuration/Game/GameValues.inl"
#include "GameCore/Configuration/Game/PlayerAccess.inl"
#include "GameCore/Configuration/Game/MapAccess.inl"
#include "GameCore/Configuration/Player/Instance.inl"
#include "GameCore/Configuration/Player/PlayerID.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Context/Configuration.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Context/EditGame.inl"
#include "GameCore/Context/ScriptSystem.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 1
#include "String/PaletteAllocator.inl"
#endif
#if AU < 3
#include "auto/Data/ArrayVariant.inl"
#include "auto/Data/TypedVariant.inl"
#include "auto/GameCore/Configuration/Game/Instance.inl"
#include "auto/GameCore/Configuration/Map/Instance.inl"
#include "auto/GameCore/Context/Globals.inl"
#include "auto/Serialization/IStream.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
