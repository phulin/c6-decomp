#if AU < 3
#include "GameAttribute.hpp"
#include "GameCore/City/BuildingYieldModifier.hpp"
#include "GameCore/City/CityIdentityPressure.hpp"
#include "GameCore/City/CityReligiousPressure.hpp"
#include "GameCore/City/ExtraGreatWorkSlots.hpp"
#include "GameCore/City/FeatureAppealModifier.hpp"
#include "GameCore/City/FeatureOverride.hpp"
#include "GameCore/City/GovernorIdentityPressure.hpp"
#include "GameCore/City/GreatWorkBuilding.hpp"
#include "GameCore/City/GreatWorkIdentityPressure.hpp"
#include "GameCore/City/GreatWorkSlot.hpp"
#include "GameCore/City/WonderIdentityPressure.hpp"
#include "GameCore/City/WonderYieldModifier.hpp"
#include "GameCore/City/YieldChangeFromFeatures.hpp"
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#endif
#if AU < 3
#include "auto/GameCore/Cache/City/Buildings.inl"
#include "auto/GameCore/Cache/Lua/ICity.inl"
#include "auto/GameCore/Cache/Lua/ICityBuildings.inl"
#endif
