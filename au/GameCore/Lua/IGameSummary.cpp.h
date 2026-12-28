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
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "FixedPointT.inl"
#include "GameCore/GameSummary/Repository.inl"
#include "GameCore/Lua/MethodWrapper.inl"
#include "GameCore/Lua/StaticInstance.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Player/ComponentIDAssignment.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentIDEquality.inl"
#include "GameCore/Player/ComponentIDInvalid.inl"
#include "GameCore/Player/ComponentIDFromPointer.inl"
#include "GameCore/Player/ComponentIDNotEqual.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDValue.inl"
#include "GameCore/Shared/GameSummaryRepository.inl"
#endif
#if AU < 3
#include "auto/GameCore/GameSummary/Instance.inl"
#include "auto/GameCore/GameSummary/InternedString.inl"
#include "auto/GameCore/Player/ComponentID.inl"
#endif
#if AU < 3
#include "auto/GameCore/Lua/IGameSummary.inl"
#endif
