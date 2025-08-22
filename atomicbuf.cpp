//=============================================================================
#ifndef ATOMICBUF_CPP
#define ATOMICBUF_CPP
//=============================================================================
#include <atomic>
#include <cstdint>
#include <cstring>
#include "atomicbuf.h"
//=============================================================================
bool AtomicBufBase::writeRaw(void* dst, const void* src, uint16_t size) {
    bool expected = false;
    if (!busy.compare_exchange_strong(expected, true,
                                        std::memory_order_acquire,
                                        std::memory_order_relaxed))
        return false;
    std::memcpy(dst, src, size);
    upd.store(true, std::memory_order_release);
    busy.store(false, std::memory_order_release);
    return true;
}
//---------------------------
void AtomicBufBase::writeWaitRaw(void* dst, const void* src, uint16_t size) {
    while (!writeRaw(dst, src, size)) { /*may be some yield()*/ }
}
//---------------------------
bool AtomicBufBase::readRaw(void* dst, const void* src, uint16_t size) {
    bool expected = false;
    if (!busy.compare_exchange_strong(expected, true,
                                        std::memory_order_acquire,
                                        std::memory_order_relaxed))
        return false;
    std::memcpy(dst, src, size);
    upd.store(false, std::memory_order_release);
    busy.store(false, std::memory_order_release);
    return true;
}
//---------------------------
void AtomicBufBase::readWaitRaw(void* dst, const void* src, uint16_t size) {
    while (!readRaw(dst, src, size)) { /*may be some yield()*/ }
}
//---------------------------
bool AtomicBufBase::updatedRaw() {
    return upd.load(std::memory_order_acquire);
}
//=============================================================================
#endif
