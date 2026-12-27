#include "prx/libSceXml/src/DomParser.hpp"
#include "prx/libSceXml/src/DomReader.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <exception>

namespace {

volatile std::size_t g_sink = 0;

void Touch(const char* text) {
    if (text != nullptr) g_sink = g_sink + std::strlen(text);
}

void Walk(const XmlDom::Reader& reader, std::uint64_t root) {
    std::array<std::uint64_t, 1024> pending{};
    std::size_t count = 0;
    pending[count++] = root;
    for (std::size_t steps = 0; count != 0 && steps < 20000; ++steps) {
        const std::uint64_t node = pending[--count];
        reader.NodeType(node);
        reader.EntityType(node);
        reader.HasChildNodes(node);
        reader.HasAttributes(node);
        Touch(reader.NodeName(node));
        Touch(reader.Text(node));
        Touch(reader.SkippedText(node));
        Touch(reader.Entity(node));
        Touch(reader.Attribute(node, "a"));
        int status = 0;
        reader.Parent(node, status);
        reader.LastChild(node);
        std::size_t attributes = 0;
        for (std::uint64_t attribute = reader.FirstAttribute(node); attribute != 0 && attributes < 1000;
                attribute = reader.NextAttribute(attribute), ++attributes) {
            Touch(reader.AttributeName(attribute));
            Touch(reader.AttributeValue(attribute));
        }
        std::size_t children = 0;
        for (std::uint64_t child = reader.FirstChild(node); child != 0 && children < 1000 && count < pending.size();
                child = reader.Sibling(child), ++children) {
            pending[count++] = child;
        }
    }
}

}

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    if (size < 1) return 0;
    XmlDom::ParseOptions options;
    options.resolveEntity = (data[0] & 1) != 0;
    options.skipWhiteSpace = (data[0] & 2) != 0;
    options.skipText = (data[0] & 4) != 0;
    const bool last = (data[0] & 8) == 0;
    try {
        const XmlDom::ParseResult result = XmlDom::Parse(data + 1, size - 1, options, last);
        if (result.status != XmlDom::StatusComplete) return 0;
        const XmlDom::Reader reader(result.buffers);
        const std::uint64_t root = reader.Root();
        if (root != 0) Walk(reader, root);
    } catch (const std::exception&) {
    }
    return 0;
}
