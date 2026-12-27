#if AU < 2
#include "Data/TypedVariant.inl"
#include "Data/VariantType.inl"
#include "FixedPointT.inl"
#include "GameCore/Player/ComponentIDAssignment.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentIDEquality.inl"
#include "GameCore/Player/ComponentIDInvalid.inl"
#include "GameCore/Player/ComponentIDFromPointer.inl"
#include "GameCore/Player/ComponentIDNotEqual.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDValue.inl"
#include "GameCore/WorldBuilder/ChangedObjectEntry.inl"
#include "GameCore/WorldBuilder/Command/Manager.inl"
#include "GameCore/WorldBuilder/Manager.inl"
#include "GameCore/WorldBuilder/ValueChangedEntry.inl"
#include "GameCore/WorldBuilder/ValueEntry.inl"
#include "MSVC2012.inl"
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "String/BasicT.inl"
#include "String/TempT.inl"
#endif
#if AU < 3
#include "auto/Data/ArrayVariant.inl"
#include "auto/Data/VariantType.inl"
#include "auto/GameCore/Player/ComponentID.inl"
#include "auto/GameCore/WorldBuilder/Manager.inl"
#include "auto/GameCore/WorldBuilder/Mod/CommonData.inl"
#include "auto/GameCore/WorldBuilder/Mod/MapSettings.inl"
#endif
