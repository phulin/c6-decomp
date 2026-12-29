#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Crypto {

class CRC {
    unsigned int m_table[256];
    unsigned int m_polynomial;
    unsigned int m_magic;
public:
    CRC(unsigned int);
    ~CRC();
    unsigned int Calc(const void *, int, unsigned int) const;
    unsigned int CalcString(const char *, unsigned int) const;
    unsigned int CalcString(const wchar_t *, unsigned int) const;
    unsigned int CalcString(const unsigned short *, unsigned int) const;
    unsigned int CalcString(const uint32_t *, unsigned int) const;
private:
    void InitTable(unsigned int);
};

inline CRC::~CRC() = default;
}
