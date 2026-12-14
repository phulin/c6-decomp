#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Deal/Item/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Deal::Item {

class Agreements : public GameCore::Diplomacy::Deal::Item::Instance {
public:
    // XP2 declaration 0x2c6b260
    virtual ~Agreements();
    // XP2 declaration 0x2c6b6e0
    virtual const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c6d1b0
    virtual const char * GetSubTypeID(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c6d1f0
    virtual const char * GetSubTypeNameID(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c6d230
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c6d2d0
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
private:
    unsigned int ms_uiTypeHash;
};

} // namespace xp2::GameCore::Diplomacy::Deal::Item
