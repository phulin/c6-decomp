#if AU < 3
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#endif
#if AU < 2
#include "GameCore/AI/CollectionIndexData.inl"
#include "GameCore/AI/GameEffectAnalysis.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/GreatPersonClassDistrictValue.inl"
#include "GameCore/Definition/GreatPersonClassName.inl"
#include "GameCore/Definition/PseudoYield.inl"
#include "GameCore/Definition/UnitAiInfoCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Player/ComponentIDAssignment.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentIDEquality.inl"
#include "GameCore/Player/ComponentIDInvalid.inl"
#include "GameCore/Player/ComponentIDFromPointer.inl"
#include "GameCore/Player/ComponentIDNotEqual.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDValue.inl"
#include "GameEffects/Memory/Allocator.inl"
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "String/Base.inl"
#include "String/BasicT.inl"
#include "String/Buffer.inl"
#include "String/TempT.inl"
#include "Types/ArrayWrapper.inl"
#include "Types/LinearAlloc/Default.inl"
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
#include "auto/GameCore/Definition/GreatPersonClass.inl"
#include "auto/GameCore/Definition/IProperties.inl"
#include "auto/GameCore/Definition/PseudoYield.inl"
#include "auto/GameCore/Definitions/Functions.inl"
#include "auto/GameCore/Player/ComponentID.inl"
#include "auto/GameCore/Utilities/Functions.inl"
#include "auto/GameEffects/ArgumentProcessor.inl"
#endif
#if AU < 3
#include "auto/GameCore/AI/AdjustDistrictGreatPersonEffect.inl"
#endif
