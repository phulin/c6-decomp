#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Diplomacy/Deal/Instance.cpp.h"

namespace Serialization {

static const int CurrentVersion_Diplomacy_Deal_Instance = 5;

// Linux XP2 RVA 0x2c67c20
OStream& operator<<(OStream& stream, const GameCore::Diplomacy::Deal::Instance& value) {
    stream << CurrentVersion_Diplomacy_Deal_Instance;
    stream << value.m_id;
    stream << value.m_ePlayer1;
    stream << value.m_ePlayer2;
    stream << value.m_bEnacted;
    stream << value.m_bIsDemand;
    stream << value.m_bIsGift;
    stream << value.m_Items.size();
    for (const auto& item : value.m_Items) {
        stream << item->GetType();
        item->Write(stream);
    }
    return stream;
}

// Linux XP2 RVA 0x2c67d00
IStream& operator>>(IStream& stream, GameCore::Diplomacy::Deal::Instance& value) {
    int version;
    stream >> version;
    if ((version & ~1) == 2) {
        unsigned int ignored;
        stream >> ignored;
    }
    value.ClearItems();
    stream >> value.m_id;
    stream >> value.m_ePlayer1;
    stream >> value.m_ePlayer2;
    stream >> value.m_bEnacted;
    ReadVersioned(stream, value.m_bIsDemand, version, 3, false);
    ReadVersioned(stream, value.m_bIsGift, version, 5, false);

    unsigned int count;
    stream >> count;
    while (count--) {
        unsigned int type;
        stream >> type;
        GameCore::Diplomacy::Deal::ItemRef item =
            GameCore::Diplomacy::Deal::Manager::CreateDealItem(
                static_cast<GameCore::Diplomacy::Deal::Item::Types>(type));
        if (item) {
            item->Read(stream);
            value.AddItem(item);
        }
    }
    return stream;
}

} // namespace Serialization
