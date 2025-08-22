//=============================================================================
#ifndef ATOMICBUF_H
#define ATOMICBUF_H
//=============================================================================
#include <atomic>
#include <cstdint>
#include <cstring>
//=============================================================================
class AtomicBufBase {
protected:
    std::atomic<bool> busy{false};
    std::atomic<bool> upd{false};

    bool writeRaw(void* dst, const void* src, uint16_t size);
    void writeWaitRaw(void* dst, const void* src, uint16_t size);
    bool readRaw(void* dst, const void* src, uint16_t size);
    void readWaitRaw(void* dst, const void* src, uint16_t size);
    bool updatedRaw();
};
//=============================================================================
template<typename T = uint32_t>
class AtomicBuf : public AtomicBufBase {
    T buf;
public:
    bool write(const T& data) {
        return writeRaw(&buf, &data, sizeof(T));
    }

    void writeWait(const T& data) {
        writeWaitRaw(&buf, &data, sizeof(T));
    }

    bool read(T& data) {
        return readRaw(&data, &buf, sizeof(T));
    }

    T read() {
        T result{};
        read(result);
        return result;
    }

    void readWait(T& data) {
        readWaitRaw(&data, &buf, sizeof(T));
    }

    T readWait() {
        T result{};
        readWait(result);
        return result;
    }

    bool updated() {
        return updatedRaw();
    }
};
//=============================================================================
#endif
