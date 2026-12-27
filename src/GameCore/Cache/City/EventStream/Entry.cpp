#include "FixedPointT.inl"
#include "Types/VectorLifetime.inl"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameAttribute.hpp"
#include "au/GameCore/Cache/City/EventStream/Entry.cpp.h"

namespace GameCore::Cache::City::EventStream {

// Linux XP2 RVA 0x2717f10
Entry::Common::Common() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f20
Entry::Growth::Growth() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f30
Entry::Culture::Culture() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f40
Entry::Gold::Gold() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f50
Entry::Religion::Religion() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f60
Entry::Districts::Districts() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f70
Entry::Trade::Trade() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f80
Entry::CulturalIdentity::CulturalIdentity() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f90
Entry::Power::Power() : m_eCommand{} {}

// Linux XP2 RVA 0x2717fa0
Entry::CityAi::CityAi() : m_eCommand{} {}

} // namespace GameCore::Cache::City::EventStream
