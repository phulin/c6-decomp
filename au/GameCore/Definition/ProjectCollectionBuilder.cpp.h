#if AU < 3
#include "GameAttribute.hpp"
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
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
#include "GameCore/Player/CityResource.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "GameCore/Player/IncursionData.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/ResourceSource.hpp"
#include "GameCore/Player/ResourceSourceSummary.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "GameCore/Definition/Project.inl"
#include "GameCore/Definition/ProjectDistrict.inl"
#include "GameCore/Definition/ProjectSpaceRace.inl"
#include "GameCore/Definition/ProjectTypeHash.inl"
#endif
#if AU < 1
#include "String/Buffer.inl"
#include "String/TempT.inl"
#endif
#if AU < 3
#include "auto/GameCore/Definition/IProperties.inl"
#include "auto/GameCore/Definition/Project.inl"
#include "auto/GameCore/Definition/ProjectCollectionBuilder.inl"
#endif
