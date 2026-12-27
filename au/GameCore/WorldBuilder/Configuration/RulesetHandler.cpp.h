#if AU < 3
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Map/SparseComponentIDGridEntry.hpp"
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
#include "GameCore/Player/ComponentIDAssignment.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentIDEquality.inl"
#include "GameCore/Player/ComponentIDInvalid.inl"
#include "GameCore/Player/ComponentIDFromPointer.inl"
#include "GameCore/Player/ComponentIDNotEqual.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDValue.inl"
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "String/Base.inl"
#include "String/BasicT.inl"
#include "String/Buffer.inl"
#include "String/PaletteAllocator.inl"
#include "String/TempT.inl"
#include "Types/Ptr64Support/Storage.inl"
#include "Types/ptr64.inl"
#endif
#if AU < 3
#include "auto/Data/ArrayVariant.inl"
#include "auto/Data/TypedVariant.inl"
#include "auto/GameCore/Configuration/Game/Instance.inl"
#include "auto/GameCore/Configuration/Map/Instance.inl"
#include "auto/GameCore/Player/ComponentID.inl"
#endif
