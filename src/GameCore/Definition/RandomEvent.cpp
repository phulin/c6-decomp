#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208520
void RandomEvent::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x2208540
void RandomEvent::SetEffectOperatorType(const char* effectOperatorType) {
    if (effectOperatorType) m_EffectOperatorType = effectOperatorType;
    else m_EffectOperatorType.reset();
    m_EffectOperatorTypeHash = effectOperatorType ? GameCore::Utilities::MakeHash(effectOperatorType) : 0;
}

// Linux XP2 RVA 0x22085c0
void RandomEvent::SetEffectString(const char* effectString) {
    if (effectString) m_EffectString = effectString;
    else m_EffectString.reset();
}

// Linux XP2 RVA 0x2208620
void RandomEvent::SetIconLarge(const char* iconLarge) {
    if (iconLarge) m_IconLarge = iconLarge;
    else m_IconLarge.reset();
}

// Linux XP2 RVA 0x2208690
void RandomEvent::SetIconSmall(const char* iconSmall) {
    if (iconSmall) m_IconSmall = iconSmall;
    else m_IconSmall.reset();
}

// Linux XP2 RVA 0x2208700
void RandomEvent::SetLongDescription(const char* longDescription) {
    if (longDescription) m_LongDescription = longDescription;
    else m_LongDescription.reset();
}

// Linux XP2 RVA 0x2208770
void RandomEvent::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2208790
void RandomEvent::SetNaturalWonder(const char* naturalWonder) {
    if (naturalWonder) m_NaturalWonder = naturalWonder;
    else m_NaturalWonder.reset();
}

// Linux XP2 RVA 0x2208800
void RandomEvent::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? GameCore::Utilities::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2245100
RandomEvent::RandomEvent() = default;

// Linux XP2 RVA 0x227f3c0
// Linux XP2 RVA 0x227f480
RandomEvent::~RandomEvent() = default;

// Linux XP2 RVA 0x231d9e0
void RandomEvent::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition
