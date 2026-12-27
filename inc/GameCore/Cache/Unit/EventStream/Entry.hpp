#pragma once

#include "Libraries.hpp"

#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/Unit/EventStream/Command.hpp"
#include "GameCore/Unit/Reflection/Constants1.hpp"
#include "GameCore/Unit/Reflection/Variants1.hpp"
#include "uint.hpp"

namespace GameCore::Cache::Unit::EventStream {

class Entry {
public:
    GameCore::Cache::Unit::EventStream::Command m_eCommand;
    GameCore::Unit::Reflection::Constants1 m_kConstants;
    GameCore::Unit::Reflection::Variants1 m_kVariants;
    ::Data::TypedVariantMap m_kProperties;
    uint m_uiMapLayer;
};

} // namespace GameCore::Cache::Unit::EventStream
