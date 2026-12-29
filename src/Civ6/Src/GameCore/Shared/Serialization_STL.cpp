#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_STL.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.parts/ArgumentDefinition.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {
OStream& operator<<(OStream&, const GameEffects::ArgumentDefinition&);
IStream& operator>>(IStream&, GameEffects::ArgumentDefinition&);
OStream& operator<<(OStream&, const GameCore::Player::ComponentID&);
IStream& operator>>(IStream&, GameCore::Player::ComponentID&);
} // namespace Serialization

// Linux XP2 RVA 0x2430810
template Serialization::OStream& Serialization::operator<< <GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >(Serialization::OStream&, std::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&);
// Linux XP2 RVA 0x2906720
template Serialization::OStream& Serialization::operator<< <GameCore::Player::ComponentID, unsigned int>(Serialization::OStream&, std::map<GameCore::Player::ComponentID, unsigned int, std::less<GameCore::Player::ComponentID>, std::allocator<std::pair<GameCore::Player::ComponentID const, unsigned int> > > const&);
// Linux XP2 RVA 0x24306c0
template Serialization::OStream& Serialization::operator<< <int, std::allocator<int> >(Serialization::OStream&, std::vector<int, std::allocator<int> > const&);
// Linux XP2 RVA 0x24308b0
template Serialization::IStream& Serialization::operator>><GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >(Serialization::IStream&, std::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >&);
// Linux XP2 RVA 0x2907c30
template Serialization::IStream& Serialization::operator>><GameCore::Player::ComponentID, unsigned int>(Serialization::IStream&, std::map<GameCore::Player::ComponentID, unsigned int, std::less<GameCore::Player::ComponentID>, std::allocator<std::pair<GameCore::Player::ComponentID const, unsigned int> > >&);
// Linux XP2 RVA 0x24307a0
template Serialization::IStream& Serialization::operator>><int, std::allocator<int> >(Serialization::IStream&, std::vector<int, std::allocator<int> >&);

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Reconstruction/inc/GameEffects/Serialization/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

namespace Serialization {

// Linux XP2 RVA 0x2d51b90
::Serialization::OStream & operator<<(::Serialization::OStream & out, const std::string & text) {
    out << static_cast<unsigned int>(text.size());
    for (unsigned int i = 0; i < text.size(); ++i) out << text.at(i);
    return out;
}

// Linux XP2 RVA 0x2d51c40
::Serialization::IStream & operator>>(::Serialization::IStream & in, std::string & text) {
    unsigned int size = 0;
    in >> size;
    text.resize(size, 'z');
    for (unsigned int i = 0; i < size; ++i) in >> text.at(i);
    return in;
}

} // namespace Serialization
