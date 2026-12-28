#if AU < 3
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/IncursionData.hpp"
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "GameAttribute.inl"
#include "GameAttributeModifier.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Player/ComponentIDAssignment.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentIDEquality.inl"
#include "GameCore/Player/ComponentIDInvalid.inl"
#include "GameCore/Player/ComponentIDFromPointer.inl"
#include "GameCore/Player/ComponentIDNotEqual.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDValue.inl"
#include "TrackedValue.inl"
#include "TrackedValueLoad.inl"
#include "TrackedValueShrinkToFit.inl"
#endif
#if AU < 3
#include "auto/GameAttribute.inl"
#include "auto/GameCore/Player/CityID.inl"
#include "auto/GameCore/Player/ComponentID.inl"
#include "auto/TrackedValue.inl"
#endif
#if AU < 3
#include "auto/GameCore/Cache/Lua/IPlayerReligion.inl"
#endif
