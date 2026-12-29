#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Economic/PlayerIndustry.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2646210
IStream& operator>>(IStream& stream, GameCore::Game::Economic::PlayerIndustry& value) {
    int version;
    stream >> version;
    stream >> value.m_ePlayer;
    stream >> value.m_eResource;
    ReadVersioned(stream, value.m_bDisabled, version, 2, false);
    return stream;
}

} // namespace Serialization
