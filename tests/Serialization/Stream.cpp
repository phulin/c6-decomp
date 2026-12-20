#include "Serialization/Stream.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/BehaviorTree/DataEntry.hpp"
#include "GameCore/Shared/GameSummaryRepository.hpp"

#include <bit>
#include <cstring>
#include <sstream>
#include <stdexcept>

namespace {
using Serialization::IStream;
using Serialization::OStream;

static_assert(!Serialization::StreamWord<GameCore::BuildingTypes>);

void check(bool ok, const char* reason) {
    if (!ok) throw std::logic_error(reason);
}

struct Input final : IStream::Service {
    mutable std::string calls;
    std::size_t offset = 1;
    std::size_t size = 8;
    void* destination = nullptr;
    const IStream::ReadRequest* pending = nullptr;
    bool reject = false;

    std::size_t GetSize() const override { calls += 's'; return size; }
    std::size_t GetOffset() const override { calls += 'o'; return offset; }

    void Read(const IStream::ReadRequest& request, void* out, std::size_t capacity) override {
        calls += 'r';
        check(request.m_uiStart == UINT32_MAX && request.m_uiAlignment == 16 &&
              request.m_uiSize == capacity && out == destination, "read request");
        if (reject) throw std::runtime_error("read rejected");
        pending = &request;
    }

    void Block() override {
        calls += 'b';
        check(pending && pending->m_uiSize == sizeof(int), "block after submission");
        *static_cast<int*>(destination) = -7;
        pending = nullptr;
    }
};

struct Output final : OStream::Service {
    const void* expected = nullptr;
    int calls = 0;
    int Write(const void* data, std::size_t count) override {
        check(data == expected && count == sizeof(int), "direct write");
        ++calls;
        return 1;
    }
};

template<class T>
void primitive(const GameCore::AI::ValueManager& rules, T value, std::string bytes) {
    std::ostringstream output;
    OStream out{output, rules, {}};
    check(&(out << value) == &out && output.str() == bytes, "output width or bits");
    std::istringstream input(bytes + "!");
    IStream in{input, rules, {}};
    T read{};
    check(&(in >> read) == &in && std::memcmp(&read, &value, sizeof(T)) == 0 &&
          in.GetSizeLeft() == 1 && input.peek() == '!', "input width or bits");

    std::istringstream short_input(bytes.substr(0, bytes.size() - 1));
    IStream truncated{short_input, rules, {}};
    T partial{};
    truncated.ReadObject(partial);
    bytes.back() = 0;
    check(short_input.fail() && short_input.eof() && truncated.GetSizeLeft() == 0 &&
          std::memcmp(&partial, bytes.data(), sizeof(T)) == 0, "short prefix");
    short_input.clear();
    check(short_input.tellg() == static_cast<std::streamoff>(sizeof(T) - 1), "short cursor");
    output.setstate(std::ios::badbit);
    out.WriteObject(value);
    check(output.fail() && output.str().size() == sizeof(T), "failed output");
}
} // namespace

void CheckPrimitiveStreams() {
    using namespace std::string_literals;
    GameCore::AI::ValueManager rules{};
    primitive(rules, true, "\x01"s);
    primitive(rules, '!', "!"s);
    primitive(rules, static_cast<unsigned char>(254), "\xfe"s);
    primitive(rules, static_cast<short>(-258), "\xfe\xfe"s);
    primitive(rules, static_cast<unsigned short>(0xabcd), "\xcd\xab"s);
    primitive(rules, -2, "\xfe\xff\xff\xff"s);
    primitive(rules, 0x89abcdefu, "\xef\xcd\xab\x89"s);
    primitive(rules, 0x123456789abcdef0L, "\xf0\xde\xbc\x9a\x78\x56\x34\x12"s);
    primitive(rules, -0.0f, "\0\0\0\x80"s);
    primitive(rules, std::bit_cast<double>(0x7ff8000000001234ULL),
              "\x34\x12\0\0\0\0\xf8\x7f"s);

    IStream::ReadRequest request(0x100000001UL, 64);
    const IStream::ReadRequest::Callback empty{};
    check(request.m_uiStart == 0xffffffffUL && request.m_uiSize == 0x100000001UL &&
          request.m_uiAlignment == 64 &&
          std::memcmp(&request.m_Callback, &empty, sizeof(empty)) == 0, "request defaults");

    std::stringstream bytes;
    Input source;
    IStream in{bytes, rules, {}};
    in.service = &source;
    check(in.GetSizeLeft() == 7 && source.calls == "osso", "size queries");
    source.offset = source.size;
    source.calls.clear();
    check(in.GetSizeLeft() == 0 && source.calls == "os", "at end");
    ++source.offset;
    check(in.GetSizeLeft() == 0 && source.calls == "osos", "past end");
    int word = 0;
    source.destination = &word;
    source.calls.clear();
    check(&(in >> word) == &in && word == -7 && source.calls == "rb", "completion");
    source.reject = true;
    try {
        in >> word;
        throw std::logic_error("ignored read exception");
    } catch (const std::runtime_error&) {
        check(source.calls == "rbr" && word == -7, "blocked after failed submission");
    }

    Output sink;
    sink.expected = &word;
    {
        OStream out{bytes, rules, {}};
        out.service = &sink;
        check(&(out << word) == &out && sink.calls == 1 && bytes.str().empty(),
              "write result ignored");
        out.service = nullptr;
        using Collection = GameCore::Shared::GameSummaryRepository::CollectionType;
        check(&(out << static_cast<GameCore::AI::BehaviorTree::DataTypes>(-2)
                    << static_cast<GameCore::City::Operations::Types::TypeHash>(-3)
                    << static_cast<Collection>(0x89abcdefu)) == &out, "enum chaining");
    }
    bytes << '!';
    check(bytes.str() == "\xfe\xff\xff\xff\xfd\xff\xff\xff\xef\xcd\xab\x89!"s,
          "enum words and borrowed output lifetime");
}
