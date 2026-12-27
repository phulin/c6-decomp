#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/City/Citizens.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Cache::CityCitizens::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    uint m_id;
    GameCore::Cache::City::Citizens::Values m_kValues;
};

} // namespace GameCore::Cache::CityCitizens::EventStream
