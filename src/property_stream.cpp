#include "c6/property_stream.hpp"
#include "c6/message_stream.hpp"

namespace c6::message_stream {
namespace {
using Hash = std::uint32_t;
using Properties = plot_yield::PropertyMap;

template<class T>
T read(std::istream& in) {
    T value;
    Read(in, value);
    return value;
}

// Data::TypedVariantMap is supplied by the Linux host executable. These
// adapters cover immediate values and nested maps used by gameplay.
constexpr Hash typed_map = 0x05000000, wide = 0x80000000;

void write_properties(std::ostream& out, const Properties& entries, PropertyKeys keys, unsigned depth) {
    if (depth > 64) throw std::invalid_argument("property nesting");
    const bool named = keys == PropertyKeys::empty_names;
    if (named && !entries.empty()) Write(out, 0x80000001u);
    Write(out, Hash(entries.size()));
    for (const auto& [hash, value] : entries) {
        Write(out, hash);
        if (named) Write(out, std::uint16_t{});
        Write(out, value.type);
        Write(out, std::uint16_t{0});
        if (value.type == 10 && value.entries) {
            Write(out, typed_map);
            Write(out, 0u);
            write_properties(out, *value.entries, keys, depth + 1);
        } else {
            if (value.entries || (value.flags & ~wide) || value.type == 10)
                throw std::invalid_argument("unsupported property");
            Write(out, value.flags);
            Write(out, 0u);
            Write(out, Hash(value.bits));
            if (value.flags & wide) Write(out, Hash(value.bits >> 32));
        }
    }
}

void read_properties(std::istream& in, Properties& entries, unsigned depth) {
    if (depth > 64) throw std::runtime_error("property nesting");
    entries.clear();
    const auto header = read<Hash>(in);
    const auto count = header >> 31 ? read<Hash>(in) : header;
    for (Hash i = 0; i < count; ++i) {
        const auto hash = read<Hash>(in);
        if ((header & 0x80000001) == 0x80000001) in.ignore(read<std::uint16_t>(in));
        plot_yield::Property value;
        Read(in, value.type);
        const auto modifiers = read<std::uint16_t>(in);
        Read(in, value.flags);
        const auto width = read<Hash>(in);
        if (modifiers || width) throw std::runtime_error("unsupported property header");
        if (value.type == 10 && value.flags == typed_map) {
            value.entries = std::make_shared<Properties>();
            read_properties(in, *value.entries, depth + 1);
        } else {
            if ((value.flags & ~wide) || value.type == 10)
                throw std::runtime_error("unsupported property");
            value.bits = read<Hash>(in);
            if (value.flags & wide) value.bits |= std::uint64_t(read<Hash>(in)) << 32;
        }
        entries.insert_or_assign(hash, std::move(value));
    }
}

} // namespace

void WriteProperties(std::ostream& out, const Properties& entries, PropertyKeys keys) {
    write_properties(out, entries, keys, 0);
}

void ReadProperties(std::istream& in, Properties& entries) {
    read_properties(in, entries, 0);
}

void WriteAttributes(std::ostream& out, const Properties& entries) {
    Write(out, Hash(entries.size()));
    for (const auto& [key, value] : entries) {
        if (value.entries || value.flags || (value.type != 2 && value.type != 3))
            throw std::invalid_argument("unsupported city attribute");
        Write(out, key);
        Write(out, Hash(value.bits));
    }
    Write(out, 0u); // Separate array-variant table.
}

void ReadAttributes(std::istream& in, Properties& entries) {
    entries.clear();
    for (auto n = read<Hash>(in); n; --n) {
        const auto key = read<Hash>(in);
        entries[key].Set(read<std::int32_t>(in));
    }
    if (read<Hash>(in)) throw std::invalid_argument("city attribute arrays require a codec");
}

} // namespace c6::message_stream
