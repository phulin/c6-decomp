#pragma once

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
namespace GameCore::City::Commands {
inline BaseHandler::BaseHandler() noexcept = default;
}
namespace GameCore::City::Commands {
inline GameCore::CityCommandTypes BaseHandler::GetType() const {
    return m_eCommandType;
}
}
namespace GameCore::City::Commands {
}
namespace GameCore::City::Commands {
inline uint BaseHandler::GetHash() const {
    return m_uiCommandTypeHash;
}
}
