#include "Localization/String.hpp"

namespace Localization {

const String String::Empty;

// Linux Civ6 VA 0x3bead70
String Lookup(const char* key) { return String(key); }

} // namespace Localization
