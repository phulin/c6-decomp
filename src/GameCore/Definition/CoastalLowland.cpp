#include "String/BasicT.inl"
#include "GameCore/Definition/CoastalLowland.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/CoastalLowland.cpp.h"













namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0270
void CoastalLowland::SetCoastalLowlandType(const char * coastalLowlandType) {
    if (coastalLowlandType) m_CoastalLowlandType = coastalLowlandType;
    else m_CoastalLowlandType.Empty();
    m_CoastalLowlandTypeHash = coastalLowlandType ? GameCore::Utilities::MakeHash(coastalLowlandType) : 0;
}



// Linux XP2 RVA 0x21f02d0
void CoastalLowland::SetFloodedEvent(const char * floodedEvent) {
    if (floodedEvent) m_FloodedEvent = floodedEvent;
    else m_FloodedEvent.Empty();
    m_FloodedEventHash = floodedEvent ? GameCore::Utilities::MakeHash(floodedEvent) : 0;
}



// Linux XP2 RVA 0x21f0330
void CoastalLowland::SetSubmergedEvent(const char * submergedEvent) {
    if (submergedEvent) m_SubmergedEvent = submergedEvent;
    else m_SubmergedEvent.Empty();
    m_SubmergedEventHash = submergedEvent ? GameCore::Utilities::MakeHash(submergedEvent) : 0;
}









} // namespace GameCore::Definition
