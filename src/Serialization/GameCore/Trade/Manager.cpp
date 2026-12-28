#include "GameCore/Trade/Manager.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Trade/Manager.cpp.h"

namespace Serialization {

static const int CurrentVersion_Trade_Manager = 1;

// Linux XP2 RVA 0x2c050b0
OStream& operator<<(OStream& stream, const GameCore::Trade::Manager& value) {
    stream << CurrentVersion_Trade_Manager;
    stream << value.m_kGraph;
    stream << value.m_iTotalRoutesCreated;
    return stream;
}

// Linux XP2 RVA 0x2c05100
IStream& operator>>(IStream& stream, GameCore::Trade::Manager& value) {
    int version;
    stream >> version;
    stream >> value.m_kGraph;
    stream >> value.m_iTotalRoutesCreated;
    return stream;
}

} // namespace Serialization
