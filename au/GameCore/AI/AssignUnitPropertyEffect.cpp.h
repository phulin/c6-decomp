#if AU < 3
#include "GameCore/AI/AiMapChange.hpp"
#endif
#if AU < 2
#include "FixedPointT.inl"
#include "GameCore/AI/GameEffectAnalysis.inl"
#include "GameEffects/Memory/Allocator.inl"
#endif
#if AU < 1
#include "String/Buffer.inl"
#include "String/TempT.inl"
#include "Types/ArrayWrapper.inl"
#include "Types/LinearAlloc/Default.inl"
#include "Types/LinearAlloc/DefaultStatic.inl"
#include "Types/LinearAlloc/LinearBlock.inl"
#include "Types/VectorLifetime.inl"
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#endif
#if AU < 3
#include "auto/GameCore/Utilities/Functions.inl"
#include "auto/GameEffects/ArgumentProcessor.inl"
#endif
