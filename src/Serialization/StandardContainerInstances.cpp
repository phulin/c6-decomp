#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "Serialization/StandardContainers.inl"

namespace Serialization {
OStream& operator<<(OStream&, const GameEffects::ArgumentDefinition&);
IStream& operator>>(IStream&, GameEffects::ArgumentDefinition&);
OStream& operator<<(OStream&, const GameCore::Player::ComponentID&);
IStream& operator>>(IStream&, GameCore::Player::ComponentID&);
} // namespace Serialization

// Linux XP2 RVA 0x2430810
template Serialization::OStream& Serialization::operator<< <GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >(Serialization::OStream&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&);
// Linux XP2 RVA 0x2906720
template Serialization::OStream& Serialization::operator<< <GameCore::Player::ComponentID, unsigned int>(Serialization::OStream&, std::__1::map<GameCore::Player::ComponentID, unsigned int, std::__1::less<GameCore::Player::ComponentID>, std::__1::allocator<std::__1::pair<GameCore::Player::ComponentID const, unsigned int> > > const&);
// Linux XP2 RVA 0x24306c0
template Serialization::OStream& Serialization::operator<< <int, std::__1::allocator<int> >(Serialization::OStream&, std::__1::vector<int, std::__1::allocator<int> > const&);
// Linux XP2 RVA 0x24308b0
template Serialization::IStream& Serialization::operator>><GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >(Serialization::IStream&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >&);
// Linux XP2 RVA 0x2907c30
template Serialization::IStream& Serialization::operator>><GameCore::Player::ComponentID, unsigned int>(Serialization::IStream&, std::__1::map<GameCore::Player::ComponentID, unsigned int, std::__1::less<GameCore::Player::ComponentID>, std::__1::allocator<std::__1::pair<GameCore::Player::ComponentID const, unsigned int> > >&);
// Linux XP2 RVA 0x24307a0
template Serialization::IStream& Serialization::operator>><int, std::__1::allocator<int> >(Serialization::IStream&, std::__1::vector<int, std::__1::allocator<int> >&);
