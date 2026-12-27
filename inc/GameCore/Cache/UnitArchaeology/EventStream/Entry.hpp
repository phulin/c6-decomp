#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Unit/Archaeology.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/UnitArchaeology/Reflection/Variants1.hpp"
#include "uint.hpp"

namespace GameCore::Cache::UnitArchaeology::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    uint m_id;
    GameCore::Cache::Unit::Archaeology::Variants m_kVariants;
};

} // namespace GameCore::Cache::UnitArchaeology::EventStream
