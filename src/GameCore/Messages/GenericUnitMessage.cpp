#include "GameCore/Messages/GenericUnitMessage.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2d23900
bool GameCore::Messages::GenericUnitMessage::GetUnreadiesTurn() const {
    return true;
}
