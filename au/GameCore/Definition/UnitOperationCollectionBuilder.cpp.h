#if AU < 2
#include "CoreComponent.inl"
#include "GameCore/Definition/UnitOperation.inl"
#include "GameCore/Utilities/Queue.inl"
#endif
#if AU < 1
#include "String/Buffer.inl"
#include "String/TempT.inl"
#include "Types/ArrayWrapper.inl"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/LinearAlloc/LinearBlock.inl"
#include "Types/VectorLifetime.inl"
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#endif
#if AU < 3
#include "auto/GameCore/Definition/IProperties.inl"
#include "auto/GameCore/Definition/UnitOperation.inl"
#include "auto/GameCore/Definition/UnitOperationCollectionBuilder.inl"
#include "auto/GameCore/Unit/Operations/Node.inl"
#include "auto/GameCore/Unit/Operations/Operation.inl"
#include "auto/GameCore/Unit/Operations/PreOperationState.inl"
#endif
