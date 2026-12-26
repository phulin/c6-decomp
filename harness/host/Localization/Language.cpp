#include <cstddef>
#include <vector>

namespace Localization {

// One language of the text database. The host also keeps its collation and its
// plural and grammar rules here, which only composing text for players uses.
class Language {
public:
    explicit Language(const char (&type)[32]);
    virtual ~Language() = default;
    const char* GetType() const;

private:
    char type[32];
    std::byte rules[416];
};

static_assert(sizeof(Language) == 456);

Language::Language(const char (&name)[32]) {
    for (std::size_t i = 0; i < sizeof(type); ++i) type[i] = name[i];
}

// Linux Civ6 VA 0x3bdd7e0
const char* Language::GetType() const { return type; }

// The host reads its languages from the text database. The harness has English.
std::vector<Language> m_languages{Language({"en_US"})};
std::size_t m_iCurrentLanguage;

// Linux Civ6 VA 0x3beab00
const Language* GetCurrentLanguage() { return &m_languages[m_iCurrentLanguage]; }

} // namespace Localization
