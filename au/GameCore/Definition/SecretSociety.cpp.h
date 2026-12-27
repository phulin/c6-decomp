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
#include "GameCore/Game/GrievanceLogItem.hpp"
#include "GameCore/Governor/GrievenceScoreModifier.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "GameCore/Player/IncursionData.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/IRequirement.hpp"
#include "GameEffects/IRequirementSet.hpp"
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Governor.inl"
#endif
#if AU < 1
#include "String/Buffer.inl"
#include "String/TempT.inl"
#endif
#if AU < 3
#include "auto/GameCore/Definition/Governor.inl"
#include "auto/GameCore/Definition/IProperties.inl"
#include "auto/GameCore/Definition/SecretSociety.inl"
#include "auto/GameCore/Utilities/Functions.inl"
#endif
