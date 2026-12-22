#include "GameCore/City/BuildingName.hpp"
#include "GameCore/City/GreatWorkSlot.hpp"
#include "GameCore/City/YieldChangeFromFeatures.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

static const int CurrentVersion = 10;

// Linux XP2 RVA 0x2862690
OStream& operator<<(OStream& stream, const GameCore::City::GreatWorkSlot& value) {
    stream << CurrentVersion;
    stream << value.m_eSlotType;
    stream << value.m_eGreatWorkIndex;
    return stream;
}

// Linux XP2 RVA 0x28626d0
IStream& operator>>(IStream& stream, GameCore::City::GreatWorkSlot& value) {
    int version;
    stream >> version;
    stream >> value.m_eSlotType;
    if (version < 5) {
        GameCore::GreatWorkObjectTypes oldObjectType;
        stream >> oldObjectType;
    }
    const bool resetIndex = version < 6;
    stream >> value.m_eGreatWorkIndex;
    if (resetIndex) value.m_eGreatWorkIndex = GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM;
    return stream;
}

// Linux XP2 RVA 0x2862740
OStream& operator<<(OStream& stream, const GameCore::City::YieldChangeFromFeatures& value) {
    stream << CurrentVersion;
    stream << value.m_eFeature;
    stream << value.m_eYield;
    stream << value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2862790
IStream& operator>>(IStream& stream, GameCore::City::YieldChangeFromFeatures& value) {
    int version;
    stream >> version;
    stream >> value.m_eFeature;
    stream >> value.m_eYield;
    stream >> value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x28627e0
OStream& operator<<(OStream& stream, const GameCore::City::BuildingName& value) {
    stream << CurrentVersion;
    stream << value.m_eBuilding;
    stream << value.m_sNameLocString;
    return stream;
}

// Linux XP2 RVA 0x2862820
IStream& operator>>(IStream& stream, GameCore::City::BuildingName& value) {
    int version;
    stream >> version;
    stream >> value.m_eBuilding;
    stream >> value.m_sNameLocString;
    return stream;
}

} // namespace Serialization
