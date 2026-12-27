#pragma once
#include "auto/Serialization/IStream.inl"
#include "auto/Serialization/OStream.inl"
#include "GameCore/AI/Control/Contract.hpp"
namespace Serialization { class IStream; class OStream; }
namespace Data {
class TypedVariantMap;
class VariantMap;
Serialization::IStream& operator>>(Serialization::IStream&, TypedVariantMap&);
Serialization::OStream& operator<<(Serialization::OStream&, const TypedVariantMap&);
Serialization::IStream& operator>>(Serialization::IStream&, VariantMap&);
Serialization::OStream& operator<<(Serialization::OStream&, const VariantMap&);
}
#include "GameCore/AI/Control/Functions.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Functions.hpp"
#include "GameCore/Configuration/Player/Functions.hpp"
#include "GameCore/Configuration/Game/Functions.hpp"
#include "Functions.hpp"
// Bodies of the save, load, compare and text functions that a class with FAutoVariable members emits.
#include "GameEffects/Memory/Allocator.inl"
#include "FAutoVariable.inl"
#include "FAutoVariableText.inl"
#include "FixedPointT.inl"
#include "Types/VectorLifetime.inl"
#include "GameCore/IndexListDestructor.inl"
#include "GameCore/ParentPtr.inl"
#include "Serialization/Functions.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/Array.inl"
#include "Serialization/Associative.inl"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "Serialization/GameContainers.inl"
#include "Serialization/Hash.inl"
#include "Serialization/RecycledIDStreams.inl"
#include "Serialization/Sequence.inl"
#include "Serialization/StandardContainers.inl"
#include "Serialization/StaticArray.inl"
#include "Serialization/StringStreams.inl"
#include "AutoVariable/ToString.inl"
