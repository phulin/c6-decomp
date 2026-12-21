#include "GameCore/City/PlayerIdentityPresence.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

static const int CurrentVersion = 14;

// Linux XP2 RVA 0x2872120
OStream& operator<<(OStream& stream, const GameCore::City::PlayerIdentityPresence& value) {
    stream << CurrentVersion;
    stream << value.ePlayer;
    stream << value.xIdentityTotal;
    stream << value.bRejectedCity;
    return stream;
}

} // namespace Serialization
