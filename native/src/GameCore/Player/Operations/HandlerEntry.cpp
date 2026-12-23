#include "GameCore/Player/Operations/HandlerEntry.hpp"
#include "String/BasicT.inl"

using Handler = GameCore::Player::Operations::HandlerEntry;
using HandlerKey = GameCore::Player::Operations::Types::TypeHash;

// Linux XP2 RVA 0x2b59fd0
template eastl::pair<const HandlerKey, Handler>::pair(const HandlerKey&, const Handler&);
