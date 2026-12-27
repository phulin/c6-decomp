#pragma once

#include "Libraries.hpp"

#include "hks/AllocTypes.hpp"
#include "hksBool.hpp"
#include "hksSize.hpp"

namespace hks {

class GenericChunkHeader {
    hksSize m_flags;
public:
    void setBlack();
    void setWhite();
    hksBool isBlack() const;
    hksBool isWhite() const;
    hksSize getSize() const;
    hks::AllocTypes getType() const;
    void setup(int, hks::AllocTypes, hksSize);
};

} // namespace hks
