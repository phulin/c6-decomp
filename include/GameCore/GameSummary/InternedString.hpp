#pragma once

namespace GameCore::GameSummary {

class InternedString {
public:
    InternedString();
    InternedString(const char * szString);
    const char * c_str() const;
    bool empty() const;
    bool matches(const char * szOther) const;
private:
    const char * m_szString;  // 0x0
};

} // namespace GameCore::GameSummary
