#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GreatWork.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 6;

// Linux XP2 RVA 0x2976ee0
OStream& operator<<(OStream& stream, const GameCore::Game::GreatWork& value) {
    stream << CurrentVersion;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eType), GameCore::Definitions::GetGreatWorkDefinitions());
    stream << value.m_ePlayer;
    stream << value.m_iTurnCreated;
    stream << value.m_szGreatPersonName;
    return stream;
}

} // namespace Serialization
