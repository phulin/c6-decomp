#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.parts/HandlerEntry.hpp"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "au/GameCore/Player/Operations/HandlerEntry.cpp.h"

using Handler = GameCore::Player::Operations::HandlerEntry;
using HandlerKey = GameCore::Player::Operations::Types::TypeHash;

// Linux XP2 RVA 0x2b59fd0
template eastl::pair<const HandlerKey, Handler>::pair(const HandlerKey&, const Handler&);
