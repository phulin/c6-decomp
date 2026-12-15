#include "GameCore/Player/NotificationID.hpp"

#include <stdexcept>

void notification_ids() {
    using GameCore::Player::NotificationID;
    NotificationID empty, source(GameCore::PlayerTypes(3), 0xfff00001u);
    if (!empty.IsInvalid() || empty.GetBits() != 0xffffffff0026ffffULL ||
        source.GetBits() != 0xfff0000100260003ULL)
        throw std::runtime_error("notification component identity");
    source.SetType(NotificationID::PLAYER_NOTIFICATION_LIST);
    const NotificationID copy(source);
    if (&(empty = source) != &empty || copy != source || empty != source)
        throw std::runtime_error("notification copies preserve a changed type");
}
