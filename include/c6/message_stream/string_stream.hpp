#pragma once

#include <iosfwd>
#include <string>

namespace c6::message_stream {
std::ostream& WriteString(std::ostream&, const std::string&);
std::istream& ReadString(std::istream&, std::string&);
} // namespace c6::message_stream
