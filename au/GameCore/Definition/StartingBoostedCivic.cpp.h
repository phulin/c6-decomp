#if AU < 3
#include "GameAttribute.hpp"
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/AI/GameRequirementSetAnalyzer.hpp"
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
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "GameCore/Definition/CivicCosts.inl"
#include "GameCore/Definition/Civic.inl"
#include "GameCore/Definition/CivicReferences.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/GrievanceEra.inl"
#include "GameCore/Definition/EraReferences.inl"
#include "GameCore/Definition/Era.inl"
#include "GameCore/Optional.inl"
#endif
#if AU < 1
#include "String/Buffer.inl"
#include "String/TempT.inl"
#endif
#if AU < 3
#include "auto/GameCore/Definition/Civic.inl"
#include "auto/GameCore/Definition/Era.inl"
#include "auto/GameCore/Definition/IProperties.inl"
#include "auto/GameCore/Definition/StartingBoostedCivic.inl"
#endif
