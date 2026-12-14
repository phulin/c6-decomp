#pragma once

#include <iosfwd>
#include <string>

namespace Simulation { struct SavedText; }

namespace Simulation::MessageStream {
std::ostream& WriteText(std::ostream&, const SavedText&, unsigned depth = 0);
std::istream& ReadText(std::istream&, SavedText&, unsigned depth = 0);
std::ostream& WriteString(std::ostream&, const std::string&);
std::istream& ReadString(std::istream&, std::string&);
} // namespace Simulation::MessageStream
