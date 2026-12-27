#include "GameCore/Definition/RandomEventTypeHash.inl"
#include "GameCore/Definition/RandomEventIndex.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/RandomEvent.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/RandomEvent.cpp.h"



























































namespace GameCore::Definition {



// Linux XP2 RVA 0x2208540
void RandomEvent::SetEffectOperatorType(const char * effectOperatorType) {
    if (effectOperatorType) m_EffectOperatorType = effectOperatorType;
    else m_EffectOperatorType.Clear();
    m_EffectOperatorTypeHash = effectOperatorType ? GameCore::Utilities::MakeHash(effectOperatorType) : 0;
}

// Linux XP2 RVA 0x22085c0
void RandomEvent::SetEffectString(const char * effectString) {
    if (effectString) m_EffectString = effectString;
    else m_EffectString.Clear();
}

// Linux XP2 RVA 0x2208620
void RandomEvent::SetIconLarge(const char * iconLarge) {
    if (iconLarge) m_IconLarge = iconLarge;
    else m_IconLarge.Clear();
}

// Linux XP2 RVA 0x2208690
void RandomEvent::SetIconSmall(const char * iconSmall) {
    if (iconSmall) m_IconSmall = iconSmall;
    else m_IconSmall.Clear();
}

// Linux XP2 RVA 0x2208700
void RandomEvent::SetLongDescription(const char * longDescription) {
    if (longDescription) m_LongDescription = longDescription;
    else m_LongDescription.Clear();
}



// Linux XP2 RVA 0x2208790
void RandomEvent::SetNaturalWonder(const char * naturalWonder) {
    if (naturalWonder) m_NaturalWonder = naturalWonder;
    else m_NaturalWonder.Clear();
}

// Linux XP2 RVA 0x2208800
void RandomEvent::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}













// Linux XP2 RVA 0x227f3c0
// Linux XP2 RVA 0x227f480
RandomEvent::~RandomEvent() = default;

















} // namespace GameCore::Definition
