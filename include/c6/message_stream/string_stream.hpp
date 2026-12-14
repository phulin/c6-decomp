#pragma once

#include <iosfwd>
#include <string>

namespace c6 { struct SavedText; }

namespace c6::message_stream {
std::ostream& WriteText(std::ostream&, const SavedText&, unsigned depth = 0);
std::istream& ReadText(std::istream&, SavedText&, unsigned depth = 0);
std::ostream& WriteString(std::ostream&, const std::string&);
std::istream& ReadString(std::istream&, std::string&);
} // namespace c6::message_stream
