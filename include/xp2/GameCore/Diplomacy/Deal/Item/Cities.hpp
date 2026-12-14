#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Deal/Item/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Deal::Item {

class Cities : public GameCore::Diplomacy::Deal::Item::Instance {
public:
    // XP2 declaration 0x2c6e5c0
    // XP2 declaration 0x2c6e5d0
    virtual ~Cities();
    // XP2 declaration 0x2c6e970
    virtual const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c6f800
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c6f830
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
private:
    unsigned int ms_uiTypeHash;
};

} // namespace xp2::GameCore::Diplomacy::Deal::Item
