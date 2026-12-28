#if AU < 2
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "String/Base.inl"
#include "String/BasicT.inl"
#include "String/Buffer.inl"
#include "String/TempT.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#endif
#if AU < 3
#include "auto/AutoVariableString.inl"
#include "auto/GameCore/AI/Operation/TeamDefinition.inl"
#include "auto/GameCore/AI/Operation/TeamRequirement.inl"
#endif
#if AU < 3
#include "auto/GameCore/AI/Operation/OperationDef.inl"
#endif
