#include "GameCore/BuildingTypes.hpp"
#include "Serialization/Sequence.inl"

namespace Serialization {

// Linux XP2 RVA 0x2b9ffd0
template<class First, class Second>
OStream& operator<<(OStream& stream, const std::pair<First, Second>& value) {
    stream << value.first;
    stream << value.second;
    return stream;
}

// Linux XP2 RVA 0x2b9fe60
template<class First, class Second>
IStream& operator>>(IStream& stream, std::pair<First, Second>& value) {
    stream >> value.first;
    stream >> value.second;
    return stream;
}

template OStream& operator<<(OStream&, const std::pair<unsigned, unsigned>&);
template IStream& operator>>(IStream&, std::pair<unsigned, unsigned>&);

// Linux XP2 RVA 0x2a60200
template OStream& operator<<(OStream&, const eastl::pair<GameCore::BuildingTypes, GameCore::BuildingTypes>&);
// Linux XP2 RVA 0x2a5ff90
template IStream& operator>>(IStream&, eastl::pair<GameCore::BuildingTypes, GameCore::BuildingTypes>&);

} // namespace Serialization
