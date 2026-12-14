#pragma once

#include <cstdint>
#include <iosfwd>

namespace c6 {
namespace builder { struct Routes; }
namespace unit_operations { struct Improvements; }
namespace trade_operations { struct Resources; }
void WriteImprovement(std::ostream&, const unit_operations::Improvements&, std::int32_t);
std::int32_t ReadImprovement(std::istream&, const unit_operations::Improvements&);
void WriteRoute(std::ostream&, const builder::Routes&, std::int32_t);
std::int32_t ReadRoute(std::istream&, const builder::Routes&);
void WriteResource(std::ostream&, const trade_operations::Resources&, std::int32_t);
std::int32_t ReadResource(std::istream&, const trade_operations::Resources&);
} // namespace c6
