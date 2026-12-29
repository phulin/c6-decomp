#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_STL.parts/StandardContainers.inl"
#include "au/Serialization/StandardContainerInstances.cpp.h"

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
