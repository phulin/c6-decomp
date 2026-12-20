#include "Serialization/PropertyStream.hpp"
#include "Serialization/MessageStream.hpp"

#include "Data/TypedVariantManager.hpp"

#include <cstring>

namespace Simulation::MessageStream {
namespace {
using Hash = std::uint32_t;
using Properties = PlotYield::PropertyMap;

template<class T>
T read(std::istream& in) {
    T value;
    Read(in, value);
    return value;
}

// The host supplies Data::TypedVariantMap. Support the gameplay subset of its
// payloads and reject other child containers before following their bytes.
constexpr Hash owned = 0x01000000, typed_map = 0x05000000, array = 0x20000000, wide = 0x80000000;
constexpr Hash borrowed_map = 0x04000000, typed_list = 0x11000000;
constexpr Hash max_buffer = 16 * 1024 * 1024;

bool raw_buffer(const PlotYield::Property& value) {
    const auto kind = value.flags & 0xff000000;
    return kind == owned || kind == (owned | array);
}

std::size_t buffer_size(const PlotYield::Property& value, bool typed) {
    const auto width = value.GetElementSize();
    const auto length = std::uint64_t(value.GetElementCount()) * width;
    if (!width || length > max_buffer || value.modifiers > 1)
        throw std::invalid_argument("invalid property buffer size");
    if (!typed) return length;
    switch (value.type) {
        case 1: case 5: if (width == 1) return length; break;
        case 6: if (width == 2) return length; break;
        case 2: case 3: case 4: if (width == 4) return length; break;
        case 0x400: case 0x401: // XP2 ComponentID and ComponentID range
        case 20: case 21: if (width == 8) return length; break;
    }
    throw std::invalid_argument("unsupported property array");
}

bool empty_array(const PlotYield::Property& value) {
    if ((value.flags && value.flags != array) || value.modifiers) return false;
    return ((value.type == 2 || value.type == 3) && value.element_size == 4) ||
           (value.type == 0x401 && value.element_size == 8);
}

// Saved configuration strings can have no buffer and still carry a
// character width or the array bit. Their inline word remains on the wire.
bool empty_string(const PlotYield::Property& value) {
    return value.type == 5 && !value.modifiers && value.element_size <= 1 &&
           (value.flags == array || (!value.flags && value.element_size == 1));
}

void check_scalar(const PlotYield::Property& value) {
    if (value.modifiers || value.element_size || !value.bytes.empty() || value.entries ||
        (value.flags & ~wide) || value.type == 10)
        throw std::invalid_argument("unsupported property");
}

template<class Table>
void write_properties(std::ostream&, const Table&, PropertyKeys, const PropertyNames&, unsigned);
template<class Table>
void read_properties(std::istream&, Table&, const PropertyNames&, unsigned);

// Both tables use ArrayVariant. Only typed entries carry the type and
// modifier prefix, so untyped buffers have no declared element type.
void write_value(std::ostream& out, const PlotYield::Property& value, PropertyKeys keys,
                 const PropertyNames& names, unsigned depth, bool typed) {
    if (typed && value.type == 11 && value.flags == typed_list && value.entries) {
        if (depth >= 64 || value.modifiers || value.element_size || !value.bytes.empty() ||
            value.entries->size() > UINT32_MAX)
            throw std::invalid_argument("invalid property list");
        Write(out, typed_list);
        Write(out, 0u);
        Write(out, Hash(value.entries->size()));
        Hash index = 0;
        for (const auto& [key, item] : *value.entries) {
            if (key != index++) throw std::invalid_argument("sparse property list");
            Write(out, item.type);
            Write(out, item.modifiers);
            write_value(out, item, keys, names, depth + 1, true);
        }
    } else if (typed && (empty_string(value) || empty_array(value)) && value.bytes.empty() && !value.entries) {
        Write(out, value.flags);
        Write(out, value.element_size);
        Write(out, Hash(value.bits));
    } else if ((!typed || value.type == 10) && value.entries) {
        if ((value.flags && value.flags != typed_map && value.flags != borrowed_map) || value.modifiers ||
            value.element_size || !value.bytes.empty())
            throw std::invalid_argument("invalid property map");
        Write(out, value.flags == borrowed_map ? borrowed_map : typed_map);
        Write(out, 0u);
        write_properties(out, *value.entries, keys, names, depth + 1);
    } else if (raw_buffer(value)) {
        if (value.entries || buffer_size(value, typed) != value.bytes.size())
            throw std::invalid_argument("invalid property buffer");
        Write(out, value.flags);
        Write(out, value.element_size);
        if (!out.write(value.bytes.data(), value.bytes.size()))
            throw std::runtime_error("property buffer write failed");
    } else {
        check_scalar(value);
        Write(out, value.flags);
        Write(out, 0u);
        Write(out, Hash(value.bits));
        if (value.flags & wide) Write(out, Hash(value.bits >> 32));
    }
}

void read_value(std::istream& in, PlotYield::Property& value, const PropertyNames& names,
                unsigned depth, bool typed) {
    Read(in, value.flags);
    Read(in, value.element_size);
    if (typed && value.type == 11 && value.flags == typed_list && !value.modifiers && !value.element_size) {
        if (depth >= 64) throw std::runtime_error("property nesting");
        value.entries = std::make_shared<Properties>();
        const auto count = read<Hash>(in);
        // Lists have no keys. Preserve order by storing dense zero-based indices.
        for (Hash i = 0; i < count; ++i) {
            auto& item = (*value.entries)[i];
            Read(in, item.type);
            Read(in, item.modifiers);
            read_value(in, item, names, depth + 1, true);
        }
    } else if (typed && empty_array(value)) {
        value.bits = read<Hash>(in);
        if (value.flags == array) {
            // Civ6 VA 0x39683b5 clears the pointer and flags, retaining element size.
            value.bits = 0;
            value.flags = 0;
        }
    } else if (typed && empty_string(value)) {
        value.bits = read<Hash>(in);
    } else if ((!typed || value.type == 10) && (value.flags == typed_map || value.flags == borrowed_map) &&
               !value.modifiers && !value.element_size) {
        value.entries = std::make_shared<Properties>();
        read_properties(in, *value.entries, names, depth + 1);
    } else if (raw_buffer(value)) {
        std::string bytes(buffer_size(value, typed), '\0');
        if (!in.read(bytes.data(), bytes.size())) throw std::runtime_error("short property buffer");
        value.SetValue(value.element_size, value.GetElementCount(), std::move(bytes), owned);
    } else {
        check_scalar(value);
        value.bits = read<Hash>(in);
        if (value.flags & wide) value.bits |= std::uint64_t(read<Hash>(in)) << 32;
    }
}

template<class Table>
void write_properties(std::ostream& out, const Table& entries, PropertyKeys keys,
                      const PropertyNames& names, unsigned depth) {
    if (depth > 64) throw std::invalid_argument("property nesting");
    if (entries.GetSize() >= 0x80000000) throw std::invalid_argument("too many properties");
    const bool named = keys != PropertyKeys::hashes;
    if (named && entries.GetSize() != 0) Write(out, 0x80000001u);
    Write(out, Hash(entries.GetSize()));
    for (const auto& [hash, value] : entries) {
        Write(out, hash);
        if (named) {
            const auto name = keys == PropertyKeys::names && names.find ? names.find(hash) : std::string{};
            const auto size = std::uint16_t(std::strlen(name.c_str()));
            Write(out, size);
            if (size && !out.write(name.data(), size)) throw std::runtime_error("property name write failed");
        }
        Write(out, value.type);
        Write(out, value.modifiers);
        write_value(out, value, keys, names, depth, true);
    }
}

template<class Table>
void read_properties(std::istream& in, Table& entries, const PropertyNames& names, unsigned depth) {
    if (depth > 64) throw std::runtime_error("property nesting");
    if constexpr (std::is_same_v<Table, Properties>) entries.clear();
    else entries = Table{};
    const auto header = read<Hash>(in);
    const auto count = header >> 31 ? read<Hash>(in) : header;
    for (Hash i = 0; i < count; ++i) {
        const auto hash = read<Hash>(in);
        if ((header & 0x80000001) == 0x80000001) {
            if (const auto size = read<std::uint16_t>(in)) {
                std::string name(size, '\0');
                if (!in.read(name.data(), size)) throw std::runtime_error("short property name");
                if (names.register_key) names.register_key(name.c_str());
            }
        }
        auto& value = entries.CreateVariant(hash);
        value.Clear();
        Read(in, value.type);
        Read(in, value.modifiers);
        read_value(in, value, names, depth, true);
    }
}

} // namespace

PropertyNames DefaultPropertyNames() {
    auto* manager = Data::TypedVariantManager::GetDefault();
    return {
        [manager](Hash key) {
            const auto it = manager->names.find(key);
            return it == manager->names.end() ? std::string{} : it->second;
        },
        [manager](const char* name) { manager->RegisterKey(name); }
    };
}

void WriteProperties(std::ostream& out, const Properties& entries, PropertyKeys keys, const PropertyNames& names) {
    write_properties(out, entries, keys, names, 0);
}

void ReadProperties(std::istream& in, Properties& entries, const PropertyNames& names) {
    read_properties(in, entries, names, 0);
}

void WriteProperties(std::ostream& out, const Data::TypedVariantVectorMap& entries, PropertyKeys keys,
                     const PropertyNames& names) {
    write_properties(out, entries, keys, names, 0);
}

void ReadProperties(std::istream& in, Data::TypedVariantVectorMap& entries, const PropertyNames& names) {
    read_properties(in, entries, names, 0);
}

void WriteAttributes(std::ostream& out, const Properties& entries, const Properties& arrays) {
    if (entries.size() > INT32_MAX || arrays.size() > INT32_MAX) throw std::invalid_argument("attribute count");
    Write(out, Hash(entries.size()));
    for (const auto& [key, value] : entries) {
        if (value.entries || value.flags || value.modifiers || value.element_size || !value.bytes.empty() ||
            (value.type != 2 && value.type != 3))
            throw std::invalid_argument("unsupported city attribute");
        Write(out, key);
        Write(out, Hash(value.bits));
    }
    Write(out, Hash(arrays.size()));
    for (const auto& [key, value] : arrays) {
        Write(out, key);
        write_value(out, value, PropertyKeys::hashes, {}, 0, false);
    }
}

void ReadAttributes(std::istream& in, Properties& entries, Properties& arrays) {
    entries.clear();
    arrays.clear();
    for (auto n = read<std::int32_t>(in); n > 0; --n) {
        const auto key = read<Hash>(in);
        entries[key].Set(read<std::int32_t>(in));
    }
    for (auto n = read<std::int32_t>(in); n > 0; --n) {
        auto& value = arrays[read<Hash>(in)];
        value.Clear();
        read_value(in, value, {}, 0, false);
    }
}

} // namespace Simulation::MessageStream
