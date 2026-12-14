#pragma once

#include "XP2/Types.hpp"

namespace GameEffects {

class IModifierCollection : public std::enable_shared_from_this<IModifierCollection> {
public:
    IModifierCollection();
    ~IModifierCollection();
    virtual bool Initialize(const CollectionParameters&) = 0;
};

} // namespace GameEffects
