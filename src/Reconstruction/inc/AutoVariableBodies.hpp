#pragma once
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
namespace Serialization { class IStream; class OStream; }
namespace Data {
class TypedVariantMap;
class VariantMap;
Serialization::IStream& operator>>(Serialization::IStream&, TypedVariantMap&);
Serialization::OStream& operator<<(Serialization::OStream&, const TypedVariantMap&);
Serialization::IStream& operator>>(Serialization::IStream&, VariantMap&);
Serialization::OStream& operator<<(Serialization::OStream&, const VariantMap&);
}
#include "Reconstruction/inc/GameCore/AI/Control/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Player/Visibility/Functions.hpp"
#include "Reconstruction/inc/GameCore/Configuration/Player/Functions.hpp"
#include "Reconstruction/inc/GameCore/Configuration/Game/Functions.hpp"
#include "Reconstruction/inc/Functions.hpp"
// Bodies of the save, load, compare and text functions that a class with FAutoVariable members emits.
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariable.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableText.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Reconstruction/src/GameCore/IndexListDestructor.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.parts/Associative.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Reconstruction/src/Serialization/GameContainers.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/Hash.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDStreams.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.parts/Sequence.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_STL.parts/StandardContainers.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.parts/StaticArray.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.parts/StringStreams.inl"
#include "Reconstruction/src/AutoVariable/ToString.inl"
