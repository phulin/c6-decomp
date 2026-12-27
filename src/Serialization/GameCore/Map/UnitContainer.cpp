#include "GameCore/Map/SparseComponentIDGrid.hpp"
#include "GameCore/Map/SparseComponentIDGridEntry.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "au/Serialization/GameCore/Map/UnitContainer.cpp.h"

namespace Serialization {

static const int UnitContainer_CurrentVersion = 1;

// Linux XP2 RVA 0x2a4dab0
OStream& operator<<(OStream& stream, const GameCore::Map::UnitContainer& value) {
    stream << UnitContainer_CurrentVersion;
    stream << value.m_uiWidth;
    stream << value.m_uiHeight;
    stream << value.m_aLayers.size();
    for (auto it = value.m_aLayers.begin(); it != value.m_aLayers.end(); ++it) {
        stream << it->GetID();
        it->GetGrid()->Write(stream);
    }
    return stream;
}

// Linux XP2 RVA 0x2a4dc50
IStream& operator>>(IStream& stream, GameCore::Map::UnitContainer& value) {
    int version;
    stream >> version;
    stream >> value.m_uiWidth;
    stream >> value.m_uiHeight;
    unsigned count;
    stream >> count;
    while (count--) {
        unsigned id;
        stream >> id;
        auto* grid = value.AddLayer(id);
        grid->Clear();
        grid->Read(stream);
    }
    return stream;
}

} // namespace Serialization
