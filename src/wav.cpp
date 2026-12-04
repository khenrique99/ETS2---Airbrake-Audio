#include "wav.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace aa {

namespace {

uint32_t readU32(const uint8_t *p) {
    return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) | (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}
uint16_t readU16(const uint8_t *p) { return static_cast<uint16_t>(p[0] | (p[1] << 8)); }

constexpr long long kMaxFileBytes = 256LL * 1024 * 1024;

// Onde ficam o formato e os dados no arquivo. Os dois leitores (bytes e arquivo) so precisam achar isto e terminam
// no mesmo prepareWav.
struct WavLayout {
    uint16_t tag = 0, channels = 0, bits = 0;
    uint32_t rate = 0;
    bool haveFormat = false;
    bool haveData = false;
    uint64_t dataOffset = 0;
    uint64_t dataLength = 0;

    void readFormat(const uint8_t *fmt) {
        tag = readU16(fmt);
        channels = readU16(fmt + 2);
        rate = readU32(fmt + 4);
        bits = readU16(fmt + 14);
        haveFormat = true;
    }
};

// Valida o formato e deixa o Wav pronto para receber as amostras.
bool prepareWav(const WavLayout &layout, Wav &out, std::string &error) {
    if (!layout.haveFormat || !layout.haveData) {
        error = "WAV sem bloco fmt/data";
        return false;
    }
    if ((layout.tag != WAVE_FORMAT_PCM && layout.tag != WAVE_FORMAT_EXTENSIBLE) || layout.bits != 16) {
        error = "so WAV PCM 16 bits e suportado";
        return false;
    }
    if (layout.channels < 1 || layout.channels > 2 || layout.rate < 8000 || layout.rate > 192000) {
        error = "numero de canais ou taxa de amostragem nao suportados";
        return false;
    }
    out.format.wFormatTag = WAVE_FORMAT_PCM;
    out.format.nChannels = layout.channels;
    out.format.nSamplesPerSec = layout.rate;
    out.format.wBitsPerSample = 16;
    out.format.nBlockAlign = static_cast<WORD>(layout.channels * 2);
    out.format.nAvgBytesPerSec = layout.rate * out.format.nBlockAlign;
    out.frames = static_cast<uint32_t>(layout.dataLength / out.format.nBlockAlign);
    if (out.frames == 0) {
        error = "WAV vazio";
        return false;
    }
    return true;
}

bool readAt(HANDLE file, uint64_t offset, void *destination, DWORD length) {
    LARGE_INTEGER position;
    position.QuadPart = static_cast<LONGLONG>(offset);
    DWORD read = 0;
    return SetFilePointerEx(file, position, nullptr, FILE_BEGIN) &&
           ReadFile(file, destination, length, &read, nullptr) && read == length;
}

struct HandleCloser {
    HANDLE handle;
    ~HandleCloser() { CloseHandle(handle); }
};

} // namespace

bool parseWav(const std::vector<uint8_t> &bytes, Wav &wav, std::string &error) {
    if (bytes.size() < 44) {
        error = "arquivo pequeno demais";
        return false;
    }
    if (std::memcmp(bytes.data(), "RIFF", 4) != 0 || std::memcmp(bytes.data() + 8, "WAVE", 4) != 0) {
        error = "nao e um arquivo WAV";
        return false;
    }

    WavLayout layout;
    for (size_t offset = 12; offset + 8 <= bytes.size();) {
        size_t chunkSize = readU32(&bytes[offset + 4]);
        const size_t body = offset + 8;
        if (body + chunkSize > bytes.size()) chunkSize = bytes.size() - body; // arquivo truncado
        if (std::memcmp(&bytes[offset], "fmt ", 4) == 0 && chunkSize >= 16) {
            layout.readFormat(&bytes[body]);
        } else if (std::memcmp(&bytes[offset], "data", 4) == 0) {
            layout.haveData = true;
            layout.dataOffset = body;
            layout.dataLength = chunkSize;
        }
        offset = body + chunkSize + (chunkSize & 1);
    }

    Wav out;
    if (!prepareWav(layout, out, error)) return false;
    out.samples.resize(static_cast<size_t>(out.frames) * out.format.nChannels);
    std::memcpy(out.samples.data(), bytes.data() + layout.dataOffset, out.samples.size() * sizeof(int16_t));
    wav = std::move(out);
    return true;
}

// Le o cabecalho e so depois os dados, direto para o vetor de amostras: sem uma copia do arquivo inteiro
// (os loops do freio passam de 9 MB e isto roda de novo a cada mudanca de ganho).
bool loadWavFile(const std::wstring &path, Wav &wav, std::string &error) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                              FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        error = "arquivo nao encontrado";
        return false;
    }
    const HandleCloser closer{file};

    LARGE_INTEGER size{};
    if (!GetFileSizeEx(file, &size) || size.QuadPart > kMaxFileBytes) {
        error = "tamanho de arquivo invalido";
        return false;
    }
    const uint64_t fileSize = static_cast<uint64_t>(size.QuadPart);
    if (fileSize < 44) {
        error = "arquivo pequeno demais";
        return false;
    }
    uint8_t header[12];
    if (!readAt(file, 0, header, sizeof(header))) {
        error = "falha ao ler o arquivo";
        return false;
    }
    if (std::memcmp(header, "RIFF", 4) != 0 || std::memcmp(header + 8, "WAVE", 4) != 0) {
        error = "nao e um arquivo WAV";
        return false;
    }

    WavLayout layout;
    for (uint64_t offset = 12; offset + 8 <= fileSize;) {
        uint8_t chunk[8];
        if (!readAt(file, offset, chunk, sizeof(chunk))) {
            error = "falha ao ler o arquivo";
            return false;
        }
        uint64_t chunkSize = readU32(chunk + 4);
        const uint64_t body = offset + 8;
        if (body + chunkSize > fileSize) chunkSize = fileSize - body; // arquivo truncado
        if (std::memcmp(chunk, "fmt ", 4) == 0 && chunkSize >= 16) {
            uint8_t fmt[16];
            if (!readAt(file, body, fmt, sizeof(fmt))) {
                error = "falha ao ler o arquivo";
                return false;
            }
            layout.readFormat(fmt);
        } else if (std::memcmp(chunk, "data", 4) == 0) {
            layout.haveData = true;
            layout.dataOffset = body;
            layout.dataLength = chunkSize;
        }
        offset = body + chunkSize + (chunkSize & 1);
    }

    Wav out;
    if (!prepareWav(layout, out, error)) return false;
    out.samples.resize(static_cast<size_t>(out.frames) * out.format.nChannels);
    const DWORD bytes = static_cast<DWORD>(out.samples.size() * sizeof(int16_t));
    if (!readAt(file, layout.dataOffset, out.samples.data(), bytes)) {
        error = "falha ao ler o arquivo";
        return false;
    }
    wav = std::move(out);
    return true;
}

void applyBoost(std::vector<int16_t> &samples, float gainDb) {
    if (gainDb <= 0.0f) return;
    const float gain = std::pow(10.0f, gainDb / 20.0f);
    constexpr float kKnee = 0.8f;
    for (int16_t &sample : samples) {
        float x = static_cast<float>(sample) / 32768.0f * gain;
        float magnitude = std::fabs(x);
        if (magnitude > kKnee) {
            magnitude = kKnee + (1.0f - kKnee) * std::tanh((magnitude - kKnee) / (1.0f - kKnee));
            x = x < 0.0f ? -magnitude : magnitude;
        }
        sample = static_cast<int16_t>(std::lround(std::max(-1.0f, std::min(1.0f, x)) * 32767.0f));
    }
}

} // namespace aa
