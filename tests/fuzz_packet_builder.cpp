/**
 * Fuzz harness for XML packet configurations and packet byte output.
 *
 * LLVMFuzzerTestOneInput() treats the fuzzer input as an XML transmit
 * configuration, parses it with tinyxml2, and asks PktTransmitCfg to build
 * the frame. Every accepted configuration therefore exercises the whole
 * field-placement, derived-length/checksum, and packet-byte-writing path,
 * while rejected configurations exercise the validation and error paths.
 *
 * Build the libFuzzer target (Clang only):
 *
 *     cmake -S . -B build/fuzz \
 *         -DCMAKE_CXX_COMPILER=clang++ \
 *         -DBABYBLARTHOR_BUILD_FUZZERS=ON
 *     cmake --build build/fuzz --target fuzz_packet_builder
 *
 * Run it against the seed corpus, writing any crashes to a directory:
 *
 *     mkdir -p artifacts
 *     build/fuzz/fuzz_packet_builder tests/fuzz_corpus \
 *         -artifact_prefix=artifacts/ -max_len=8192
 *
 * A standalone (no libFuzzer) driver is provided for smoke testing on a
 * compiler without libFuzzer support by defining BABYBL_FUZZ_STANDALONE:
 * it runs each file named on the command line, or standard input once.
 */

#include "pkt_transmit_cfg.h"

#include "tinyxml2.h"

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>

namespace
{
// Keep a single execution cheap; real configurations are far smaller than
// this, so anything larger is not worth parsing.
constexpr size_t kMaxInputBytes = 64 * 1024;

// The builder prints field placement to std::cout and validation failures to
// std::cerr. Fuzzing intentionally feeds invalid input, so swallow both to
// keep the fuzzer's own output readable.
class StreamSilencer
{
  public:
    StreamSilencer()
        : m_savedOut(std::cout.rdbuf(m_sink.rdbuf())),
          m_savedErr(std::cerr.rdbuf(m_sink.rdbuf()))
    {
    }

    ~StreamSilencer()
    {
        std::cout.rdbuf(m_savedOut);
        std::cerr.rdbuf(m_savedErr);
    }

    StreamSilencer(const StreamSilencer &) = delete;
    StreamSilencer &operator=(const StreamSilencer &) = delete;

  private:
    std::ostringstream m_sink;
    std::streambuf *m_savedOut;
    std::streambuf *m_savedErr;
};

int RunOneInput(const uint8_t *data, size_t size)
{
    if (size > kMaxInputBytes)
    {
        return 0;
    }

    // tinyxml2 wants a NUL-terminated buffer for the overloads used below, so
    // copy into a std::string which guarantees that.
    const std::string xml(reinterpret_cast<const char *>(data), size);

    StreamSilencer silence;
    tinyxml2::XMLDocument doc;
    if (doc.Parse(xml.c_str(), xml.size()) != tinyxml2::XML_SUCCESS)
    {
        return 0;
    }

    PktTransmitCfg cfg;
    cfg.BuildTransmitPacket(&doc);
    return 0;
}
} // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    return RunOneInput(data, size);
}

#if defined(BABYBL_FUZZ_STANDALONE)
namespace
{
int RunFile(const std::string &path)
{
    std::ifstream in(path, std::ios::binary);
    if (!in)
    {
        std::cerr << "cannot open " << path << std::endl;
        return 1;
    }
    const std::string bytes((std::istreambuf_iterator<char>(in)),
        std::istreambuf_iterator<char>());
    return LLVMFuzzerTestOneInput(
        reinterpret_cast<const uint8_t *>(bytes.data()), bytes.size());
}
} // namespace

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        const std::string bytes(
            (std::istreambuf_iterator<char>(std::cin)),
            std::istreambuf_iterator<char>());
        return LLVMFuzzerTestOneInput(
            reinterpret_cast<const uint8_t *>(bytes.data()), bytes.size());
    }

    int result = 0;
    for (int i = 1; i < argc; ++i)
    {
        result |= RunFile(argv[i]);
    }
    return result;
}
#endif
