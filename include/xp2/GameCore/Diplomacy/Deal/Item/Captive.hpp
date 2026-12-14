#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Deal/Item/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Deal::Item {

class Captive : public GameCore::Diplomacy::Deal::Item::Instance {
public:
    // XP2 declaration 0x2c6dc50
    // XP2 declaration 0x2c6dc60
    virtual ~Captive();
    // XP2 declaration 0x2c6e390
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c6e450
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c6e460
    virtual const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;
private:
    unsigned int ms_uiTypeHash;
};

} // namespace xp2::GameCore::Diplomacy::Deal::Item
