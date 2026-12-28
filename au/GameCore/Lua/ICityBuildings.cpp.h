#if AU < 3
#include "GameAttribute.hpp"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/City/CityIdentityPressure.hpp"
#include "GameCore/City/CityReligiousPressure.hpp"
#include "GameCore/City/FeatureAppealModifier.hpp"
#include "GameCore/City/FeatureOverride.hpp"
#include "GameCore/City/GovernorIdentityPressure.hpp"
#include "GameCore/City/GreatWorkIdentityPressure.hpp"
#include "GameCore/City/WonderIdentityPressure.hpp"
#include "GameCore/Game/Climate/NotificationData.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/PossibleEvent.hpp"
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/Map/SparseComponentIDGridEntry.hpp"
#include "GameCore/MomentDataTypes.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "GameCore/City/Buildings.inl"
#include "GameCore/ParentPtr.inl"
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "Types/ArrayWrapper.inl"
#include "Types/LinearAlloc/Default.inl"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/LinearAlloc/DefaultStatic.inl"
#include "Types/LinearAlloc/LinearBlock.inl"
#include "Types/Ptr64Support/Storage.inl"
#include "Types/VectorLifetime.inl"
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#include "Types/ptr64.inl"
#endif
#if AU < 3
#include "auto/GameCore/City/Buildings.inl"
#endif
#if AU < 3
#include "auto/GameCore/Lua/ICityBuildings.inl"
#endif
