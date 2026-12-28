#if AU < 3
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/WorldBuilder/Mod/LocalizationLanguageTable.hpp"
#include "GameCore/WorldBuilder/Mod/LocalizationPair.hpp"
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "FixedPointT.inl"
#include "GameCore/Lua/MethodWrapper.inl"
#include "GameCore/Lua/StaticInstance.inl"
#include "GameCore/Player/ComponentIDAssignment.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentIDEquality.inl"
#include "GameCore/Player/ComponentIDInvalid.inl"
#include "GameCore/Player/ComponentIDFromPointer.inl"
#include "GameCore/Player/ComponentIDNotEqual.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDValue.inl"
#include "GameCore/WorldBuilder/Command/Manager.inl"
#include "GameCore/WorldBuilder/Manager.inl"
#include "MSVC2012.inl"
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
#include "auto/GameCore/Player/ComponentID.inl"
#include "auto/GameCore/WorldBuilder/ChangedObjects.inl"
#include "auto/GameCore/WorldBuilder/Manager.inl"
#include "auto/GameCore/WorldBuilder/Mod/CommonData.inl"
#include "auto/GameCore/WorldBuilder/Mod/MapSettings.inl"
#include "auto/GameCore/WorldBuilder/Mod/MetaData.inl"
#endif
#if AU < 3
#include "auto/GameCore/Lua/IWorldBuilderManager_Inactive.inl"
#endif
