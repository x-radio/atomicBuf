# AtomicBuf

## Overview
AtomicBuf is a lightweight, thread-safe atomic buffer template class for C++11, designed for lock-free data exchange in multi-threaded and multi-core environments. It uses std::atomic flags to ensure safe read/write operations without mutex overhead.

## Purpose
- Provides atomic data sharing between tasks or CPU cores
- Enables non-blocking read/write operations for real-time applications
- Minimizes latency in critical data exchange scenarios

## Features
- **Template-based**: Supports any data type with configurable buffer size
- **Lock-free operations**: Uses std::atomic with acquire/release semantics
- **Non-blocking API**: Try-read/write methods with immediate return
- **Blocking API**: Wait methods for guaranteed operation completion
- **Status checking**: Check if buffer has been updated since last read
- **Memory safe**: Proper memory barriers and copy semantics

## Usage
```cpp
AtomicBuf<MyStruct> buffer;

// Writer thread
MyStruct data = {1, 2.0f, "test"};
if (buffer.write(data)) {
    // Write successful
}

// Reader thread
MyStruct result;
if (buffer.read(result)) {
    // Read successful
}
```
## License
MIT License
