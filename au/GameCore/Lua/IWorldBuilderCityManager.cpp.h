#if AU < 3
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"
#include "value_type.hpp"
#endif
#if AU < 2
#include "GameCore/Player/ComponentIDAssignment.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentIDEquality.inl"
#include "GameCore/Player/ComponentIDInvalid.inl"
#include "GameCore/Player/ComponentIDFromPointer.inl"
#include "GameCore/Player/ComponentIDNotEqual.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDValue.inl"
#include "MSVC2012.inl"
#endif
#if AU < 3
#include "auto/GameCore/Player/ComponentID.inl"
#include "auto/GameCore/Requirements/Results.inl"
#include "auto/GameCore/WorldBuilder/ChangedObjects.inl"
#endif
#if AU < 3
#include "auto/GameCore/Lua/IWorldBuilderCityManager.inl"
#endif
#if AU < 4
#include "auto/GameCore/Player/CityID.inl"
#endif
